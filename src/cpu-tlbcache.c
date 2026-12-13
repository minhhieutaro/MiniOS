/*
 * Copyright (C) 2024 pdnguyen of the HCMC University of Technology
 */
/*
 * Source Code License Grant: Authors hereby grants to Licensee 
 * a personal to use and modify the Licensed Source Code for 
 * the sole purpose of studying during attending the course CO2018.
 */
//#ifdef MM_TLB
/*
 * Memory physical based TLB Cache
 * TLB cache module tlb/tlbcache.c
 *
 * TLB cache is physically memory phy
 * supports random access 
 * and runs at high speed
 */


#include "mm.h"
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
static pthread_mutex_t tlb_lock = PTHREAD_MUTEX_INITIALIZER;
#define init_tlbcache(mp,sz,...) init_memphy(mp, sz, (1, ##__VA_ARGS__))

/*
 *  tlb_cache_read read TLB cache device
 *  @mp: memphy struct
 *  @pid: process id
 *  @pgnum: page number
 *  @value: obtained value
 */
int tlb_cache_read(struct memphy_struct * mp, int pid, int pgnum) //, BYTE value)
{
   /* TODO: the identify info is mapped to 
    *      cache line by employing:
    *      direct mapped, associated mapping etc.
    */
    pthread_mutex_lock(&tlb_lock);
    struct tlb_struct *temp = mp->tlb_head;
   while (temp != NULL)
   {
      if (temp->page_number == pgnum)
      {
         temp->freq++;
         pthread_mutex_unlock(&tlb_lock);
         return temp->frame_number;
      }
      temp = temp->next;
   }
   pthread_mutex_unlock(&tlb_lock);
   return -1;
}

/*
 *  tlb_cache_write write TLB cache device
 *  @mp: memphy struct
 *  @pid: process id
 *  @pgnum: page number
 *  @value: obtained value
 */
int tlb_cache_write(struct memphy_struct *mp, int pid, int pgnum, int offset, struct pcb_t *proc)
{
   /* TODO: the identify info is mapped to 
    *      cache line by employing:
    *      direct mapped, associated mapping etc.
    */
    if ( mp == NULL ) return -1;
    pthread_mutex_lock(&tlb_lock);
    if ( mp->size < mp->maxsz)
    {
      struct tlb_struct* new_tlb = (struct tlb_struct*) malloc(sizeof(struct tlb_struct));
      new_tlb->page_number = pgnum;
      new_tlb->frame_number = PAGING_FPN(proc->mm->pgd[pgnum]); //(pgnum << PAGING_ADDR_FPN_LOBIT) + offset; /* Mai hoi Quang */
      new_tlb->freq = 1;

      new_tlb->next = mp->tlb_head;
      mp->tlb_head = new_tlb;
      
      mp->size += 1;
      pthread_mutex_unlock(&tlb_lock);
      return 0;
    }
    /* if mp->size == mp->maxsz */
    struct tlb_struct* victim = mp->tlb_head;
    struct tlb_struct* temp = mp->tlb_head;
    while (temp != NULL)
   {
   	if ( temp->freq < victim->freq ) 
   		victim = temp;
   	temp = temp->next;
   }
   /* overwrite victim */
   victim->page_number = pgnum;
   victim->frame_number = proc->mm->pgd[pgnum];
   victim->freq = 1;
   pthread_mutex_unlock(&tlb_lock);
   return 0;
}

/*
 *  TLBMEMPHY_read natively supports MEMPHY device interfaces
 *  @mp: memphy struct
 *  @addr: address
 *  @value: obtained value
 */
int TLBMEMPHY_read(struct memphy_struct * mp, int addr, BYTE *value)
{
   if (mp == NULL)
     return -1;

   /* TLB cached is random access by native */
   *value = mp->storage[addr];

   return 0;
}


/*
 *  TLBMEMPHY_write natively supports MEMPHY device interfaces
 *  @mp: memphy struct
 *  @addr: address
 *  @data: written data
 */
int TLBMEMPHY_write(struct memphy_struct * mp, int addr, BYTE data)
{
   if (mp == NULL)
     return -1;

   /* TLB cached is random access by native */
   mp->storage[addr] = data;

   return 0;
}

/*
 *  TLBMEMPHY_format natively supports MEMPHY device interfaces
 *  @mp: memphy struct
 */


int TLBMEMPHY_dump(struct memphy_struct * mp)
{
   /*TODO dump memphy contnt mp->storage 
    *     for tracing the memory content
    */
struct tlb_struct *temp = mp->tlb_head;
   printf("\n--TLB DUMP--\n");
   while (temp != NULL)
   {
      printf("Page number: %u ---- Frame number: %u\n", temp->page_number, temp->frame_number);
      temp = temp->next;
   }
   return 0;
}


/*
 *  Init TLBMEMPHY struct
 */
int init_tlbmemphy(struct memphy_struct *mp, int max_size)
{
   mp->storage = (BYTE *)malloc(max_size*sizeof(BYTE));
   mp->maxsz = max_size / PAGING_PAGESZ;
   mp->size = 0;
   mp->tlb_head = NULL;

   mp->pid = -1;
   mp->rdmflg = 1;
   mp->hit_cnt = 0;
   mp->miss_cnt = 0;
   
   pthread_mutex_init(&tlb_lock, NULL);
   return 0;
}

//#endif
