/*
 * Copyright (C) 2024 pdnguyen of the HCMC University of Technology
 */
/*
 * Source Code License Grant: Authors hereby grants to Licensee
 * a personal to use and modify the Licensed Source Code for
 * the sole purpose of studying during attending the course CO2018.
 */
// #ifdef CPU_TLB
/*
 * CPU TLB
 * TLB module cpu/cpu-tlb.c
 */

#include "mm.h"
#include <stdlib.h>
#include <stdio.h>



/*
int tlb_change_all_page_tables_of(struct pcb_t *proc, struct memphy_struct *mp)
{
   int temp = mp->maxsz;
   int pgd_size = sizeof(proc->mm->pgd)/sizeof(proc->mm->pgd[0]);
   printf("\npgd_size: %d", pgd_size); printf("\n");
   if (temp > pgd_size)  temp  = pgd_size;
   //printf("%d hhhh/n", proc->mm->pgd_size);

  mp->tlb_head = malloc(sizeof(struct tlb_struct));
  struct tlb_struct *current = mp->tlb_head;
 
  
  for (int i = 0; i < temp; i++)
  {
    int pte = PAGING_FPN(proc->mm->pgd[i]);
   // printf("%d\n", pte);
    if (PAGING_PAGE_PRESENT(pte))
    {
    current->page_number = i;
    current->frame_number = PAGING_FPN(proc->mm->pgd[current->page_number]);
    current->freq = 0;
    
    current->next = malloc(sizeof(struct tlb_struct));
    current = current->next;
    }
    else break;
  } 
  return 0;
}
*/
 int tlb_change_all_page_tables_of(struct pcb_t *proc, struct memphy_struct *mp)
{
  if (!proc || !mp || !proc->mm || !proc->mm->pgd) {
    return -1; 
  }

  int temp = (mp->maxsz > proc->mm->pgd_size) ? proc->mm->pgd_size : mp->maxsz;
  //printf("\npgd_size: %d", proc->mm->pgd_size); printf("\n");
  struct tlb_struct *current = NULL;
  struct tlb_struct **nextPtr = &mp->tlb_head;

  for (int i = 0; i < temp; i++) {
    int pte = PAGING_FPN(proc->mm->pgd[i]);
    if (PAGING_PAGE_PRESENT(pte)) {
      *nextPtr = malloc(sizeof(struct tlb_struct));
      if (!*nextPtr) {
        return -1; // Memory allocation failed
      }
      current = *nextPtr;
      current->page_number = i;
      current->frame_number = PAGING_FPN(proc->mm->pgd[i]);
      current->freq = 0;
      current->next = NULL;
      nextPtr = &current->next;
      mp->size++;
    }
  }
  printf("\n--Change all page table--");
  TLBMEMPHY_dump(proc->tlb);
  return 0;
}

int tlb_flush_tlb_of(struct pcb_t *proc, struct memphy_struct *mp)
{
  /* TODO flush tlb cached*/

  if (proc->pid != mp->pid)
  {

    struct tlb_struct *current = mp->tlb_head;
    struct tlb_struct *next;

    while (current != NULL)
    {
      next = current->next;
      free(current);
      current = NULL;
      current = next;
      mp->size--;
    }
    mp->size = 0;
    mp->pid = proc->pid;
    mp->tlb_head = NULL;
    tlb_change_all_page_tables_of(proc, mp);
   // printf("TLB pid thứ nhất: %d\n", proc->pid);
   // printf("TLB pid thứ hai: %d\n", mp->pid);
  }

  return 0;
}

/*tlballoc - CPU TLB-based allocate a region memory
 *@proc:  Process executing the instruction
 *@size: allocated size
 *@reg_index: memory region ID (used to identify variable in symbole table)
 */
int tlballoc(struct pcb_t *proc, uint32_t size, uint32_t reg_index)
{
  int addr, val, increase = 0;
  if (proc->tlb->pid != proc->pid)
  {
    tlb_flush_tlb_of(proc, proc->tlb);
    proc->tlb->pid = proc->pid;
  }

  /* By default using vmaid = 0 */
 // printf("TLB pid increase: %d\n", increase);
  val = __alloc(proc, 0, reg_index, size, &addr, &increase);
 // printf("TLB pid val: %d\n", val);
  if (val == -1)
    return -1;

  int pgn = PAGING_PGN(addr);

  if (increase == 0)
  {
    struct tlb_struct *temp = proc->tlb->tlb_head;
    while (temp != NULL)
    {
      if (temp->page_number == pgn)
      {
        temp->freq++;
        return 0;
      }
      temp = temp->next;
    }
    val = tlb_cache_write(proc->tlb, proc->pid, pgn, 0, proc);
    return val;
  }
  else
  {

    for (int i = 0; i < increase; i++)
    {
      val = tlb_cache_write(proc->tlb, proc->pid, pgn + i, 0, proc);
      //printf("Truoc for return: %d\n", increase);
      return val;
    }
  }
//   /* TODO update TLB CACHED frame num of the new allocated page(s)*/
//   /* by using tlb_cache_read()/tlb_cache_write()*/
  return val;
//  return 0;
}

/*pgfree - CPU TLB-based free a region memory
 *@proc: Process executing the instruction
 *@size: allocated size
 *@reg_index: memory region ID (used to identify variable in symbole table)
 */

int tlbfree_data(struct pcb_t *proc, uint32_t reg_index) {
  if (!proc || !proc->mm || !proc->tlb) {
    return -1; 
  }

  if (__free(proc, 0, reg_index) != 0) {
    return -1; 
  }

  if (proc->tlb->pid != proc->pid) {
    tlb_flush_tlb_of(proc, proc->tlb);
  }
  proc->tlb->pid = proc->pid;

  struct vm_rg_struct delete_rg = proc->mm->symrgtbl[reg_index];
  unsigned long rgSize = delete_rg.rg_end - delete_rg.rg_start;
  int number_of_page = PAGING_PAGE_ALIGNSZ(rgSize) / PAGING_PAGESZ;
  int pgn = PAGING_PGN(delete_rg.rg_start);

  struct tlb_struct **pp = &proc->tlb->tlb_head;
  while (*pp) {
    int current_page_number = (*pp)->page_number;
    if (current_page_number >= pgn && current_page_number < pgn + number_of_page) {
      struct tlb_struct *obsolete = *pp;
      *pp = obsolete->next;
      free(obsolete);
    } else {
      pp = &(*pp)->next; 
    }
  }
  return 0;
}

/*tlbread - CPU TLB-based read a region memory
 *@proc: Process executing the instruction
 *@source: index of source register
 *@offset: source address = [source] + [offset]
 *@destination: destination storage
 */
int tlbread(struct pcb_t *proc, uint32_t source,
            uint32_t offset, uint32_t destination)
{
  BYTE data;
  int frmnum = -1;

  /* TODO retrieve TLB CACHED frame num of accessing page(s)*/
  /* by using tlb_cache_read()/tlb_cache_write()*/
  /* frmnum is return value of tlb_cache_read/write value*/
  if (proc->tlb->pid != proc->pid)
  {
    tlb_flush_tlb_of(proc, proc->tlb);
    proc->tlb->pid = proc->pid;
  }
  struct vm_rg_struct *currg = get_symrg_byid(proc->mm, source);
  int pgn = PAGING_PGN(currg->rg_start);
  frmnum = tlb_cache_read(proc->tlb, proc->pid, pgn);

#ifdef IODUMP
  if (frmnum >= 0)
  {
    printf("TLB hit at read region=%d offset=%d\n",
           source, offset);
           proc->tlb->hit_cnt++;
  }
  else
  {
    printf("TLB miss at read region=%d offset=%d\n",
           source, offset);
           proc->tlb->miss_cnt++;
  }
#ifdef PAGETBL_DUMP
  print_pgtbl(proc, 0, -1); // print max TBL
#endif
  MEMPHY_dump(proc->mram);
#endif
	
  int val = -1;
  if (frmnum >= 0)
  {
    int phyaddr = (frmnum << PAGING_ADDR_FPN_LOBIT) + offset;
    val = TLBMEMPHY_read(proc->mram, phyaddr, &data);
    /* destination = (uint32_t)data;*/ /* ???? */ 
    val = TLBMEMPHY_write(proc->mram, destination, data);
  }
  else
  {  val = __read(proc, 0, source, offset, &data);}
  // printf("\nval: %d\n", val);
  if (val == -1)
    return -1;
   
  /* TODO update TLB CACHED with frame num of recent accessing page(s)*/
  /* by using tlb_cache_read()/tlb_cache_write()*/
  if (frmnum >= 0)
    return 0;
  else
  {
    val = tlb_cache_write(proc->tlb, proc->pid, source, offset, proc); 
    if (val == -1)   
      return -1;
  }
  // Print tlb after update //
  TLBMEMPHY_dump(proc->tlb);
  return val;
  //return 0;
}

/*tlbwrite - CPU TLB-based write a region memory
 *@proc: Process executing the instruction
 *@data: data to be wrttien into memory
 *@destination: index of destination register
 *@offset: destination address = [destination] + [offset]
 */
int tlbwrite(struct pcb_t *proc, BYTE data,
             uint32_t destination, uint32_t offset)
{
  int val;
  int frmnum = -1;
  // BYTE frmnum = -1;

  if (proc->tlb->pid != proc->pid)
  {
    tlb_flush_tlb_of(proc, proc->tlb);
    proc->tlb->pid = proc->pid;
  }
  struct vm_rg_struct *currg = get_symrg_byid(proc->mm, destination);
  int pgn = PAGING_PGN(currg->rg_start);
  frmnum = tlb_cache_read(proc->tlb, proc->pid, pgn);

  /* TODO retrieve TLB CACHED frame num of accessing page(s))*/
  /* by using tlb_cache_read()/tlb_cache_write()
  frmnum is return value of tlb_cache_read/write value*/

#ifdef IODUMP
  if (frmnum >= 0)
  {
    printf("TLB hit at write region=%d offset=%d value=%d\n",
           destination, offset, data);
                proc->tlb->hit_cnt++;
  }
  else
  {
    printf("TLB miss at write region=%d offset=%d value=%d\n",
           destination, offset, data);
                proc->tlb->miss_cnt++;
  }
#ifdef PAGETBL_DUMP
  print_pgtbl(proc, 0, -1); // print max TBL
#endif
  MEMPHY_dump(proc->mram);
#endif
  /* TODO update TLB CACHED with frame num of recent accessing page(s)*/
  /* by using tlb_cache_read()/tlb_cache_write()*/
  if (frmnum >= 0)
  {
    int phyaddr = (frmnum << PAGING_ADDR_FPN_LOBIT) + offset;
    val = TLBMEMPHY_write(proc->mram, phyaddr, data);
    //  val = TLBMEMPHY_write(proc->mram, frmnum+offset, data);
  }
  else
  {
    val = __write(proc, 0, destination, offset, data);
    if (val == -1)
      return -1;
    val = tlb_cache_write(proc->tlb, proc->pid, pgn, offset, proc);
  }
  // Print tlb after update //
  TLBMEMPHY_dump(proc->tlb);
  return val;
  //return 0;
}

// #endif
