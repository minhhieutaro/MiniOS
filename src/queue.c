#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include <pthread.h>

int empty(struct queue_t * q) {
        if (q == NULL) return 1;
	return (q->size == 0);
}

void enqueue(struct queue_t * q, struct pcb_t * proc) {
        /* TODO: put a new process to queue [q] */
        /* if (q->size == MAX_QUEUE_SIZE)
        {
                perror("Queue is full\n");
                exit(1);
        }
        if (q->size < MAX_QUEUE_SIZE)
        {
                q->proc[q->size] = proc;
               // q->tail = (q->tail + 1)%MAX_QUEUE_SIZE;
                q->size++;
              //  mlq_proc++;
        } */
         if ((q->tail + 1) % MAX_QUEUE_SIZE == q->head)
        {
                printf("The queue is full\n");
                return;
        }
        else if (q->head == -1)
        {
                q->head = 0;
                q->tail = 0;
                q->proc[0] = proc;
                q->size++;
        }
        else 
        {
                q->tail = (q->tail+1) % MAX_QUEUE_SIZE;
                q->proc[q->tail] = proc;
                q->size++;
        }

}

struct pcb_t * dequeue(struct queue_t * q) {
        /* TODO: return a pcb whose prioprity is the highest
         * in the queue [q] and remember to remove it from q
         * */
        /* if (empty(q)==1) return NULL;

                struct pcb_t* proc = q->proc[0];
                
                for (int i=0; i<q->size-1;i++)
                {
                        q->proc[i] = q->proc[i+1];
                }
                q->proc[q->size-1] = NULL;
                q->size--;
               // mlq_proc--;
               return proc; */
          if (q->size == 0)
        {
                printf("The queue is empty \n");
                return NULL;
        }
        else if (q->head == q->tail)
        {
                struct pcb_t *temp = q->proc[q->head];
                q->head = q->tail = -1;
                q->size--;
                return temp;
        }
        else{
                struct pcb_t *temp = q->proc[q->head];
                q->head = (q->head + 1)%MAX_QUEUE_SIZE;
                q->size--;
                return temp;
        }

}

