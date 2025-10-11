/*
dqlib.c
Daniel Detore, October 11, 2025
An updated version of the qlib library which allocates queue space dynamically.
Memory is not freed until the entire queue is deleted. The element is simply removed.
Original documentation notes left below for historical purposes.
*/

/*
 * qlib.c              Matt Bishop		April 1, 2005
 *
 * Implement a very robust "queue of integers" module. This
 * code could safely be used in any program. This package allows
 * up to MAXQ queues of up to MAXELT elements of type QELT.
 *
 * Internal Representation:
 * An array of pointers queues[] contains pointers to each
 * queue; the pointer is NULL if the queue has not been created.
 * Creation is from the lowest index up. The queue structure
 * (type QUEUE) contains the queue array, a head index, a count
 * of elements, and a ticket number (see "External Representation"
 * below).
 *
 * External Representation
 * All queues are referenced by "tickets" which (to the caller)
 * are simply integers. These tickets contain an index number and
 * a nonce. The index number refers to the element in queues[];
 * the nonce, to the version of the queue (we need this because
 * if a user is allocated a queue with ticket A, and deletes
 * that queue and creates a new one, the index in A will refer to
 * the new queue -- and we do not want that!)
 *
 * This code is for DEMONSTRATION purposes only. It emphasizes
 * robust programming. Real live production code would use other
 * constructs to improve efficiency (maximize use of pointers,
 * perhaps ...)
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dqlib.h"

/*
 * various macros
 */
/*#define DEBUG			 	includes a queue lister for debugging */
#define MAXQ	1024		/* max number of queues */
#define MAXELT	1024		/* max number of elements per queue */
#define IOFFSET	0x1221		/* used to hide index number in ticket */
#define NOFFSET	0x0502		/* used to hide nonce in ticket */

/*
 * the queue structure
 */
typedef int QELT;		/* type of element being queued */
typedef struct queue {
    QTICKET ticket;		/* contains unique queue ID */
    QELT *que;			/* pointer to the dyanamicall allocated queue */
    int head;			/* head index in que of the queue */
    int count;			/* number of elements in queue */
    int size; 			/* maximum elements allowed in the queue */
} QUEUE;

/*
 * error handling
 * all errors are returned as an integer code, and a string
 * amplifying the error is saved in here; this can then be
 * printed
 */
char qe_errbuf[256] = "no error";	/* the error message buffer */
/* macros to fill it */
#define ERRBUF(str)	(void) strncpy(qe_errbuf, str, sizeof(qe_errbuf))
#define ERRBUF2(str,n)		(void) sprintf(qe_errbuf, str, n)
#define ERRBUF3(str,n,m)	(void) sprintf(qe_errbuf, str, n, m)

/*
 * global variables
 */
static QUEUE *queues[MAXQ];			/* the queues */
/* nonce generator -- this MUST be */
/* non-zero always 		   */
static unsigned int noncectr = 1;

/*
 * generate a ticket number
 * this is an integer: 
 * 	* index number + OFFSET,,nonce
 * WARNING: both quantities must fit into 16 bits
 *
 * PARAMETERS:	int index	index number
 * RETURNED:	QTICKET		ticket of corresponding queue
 * ERRORS:	
 * QE_INTINCON	* index + OFFSET is too big
 *				* nonce is too big
 *              * nonce is zero
 *				* index is out of range
 *				(qe_errbuf has disambiguating string)
 * EXCEPTIONS:	none
 */
static QTICKET qtktref(unsigned int index)
{
    unsigned int high;	/* high 16 bits of ticket (index) */
    unsigned int low;	/* low 16 bits of ticket (nonce) */

    /* sanity check argument; called internally ... */
    if (index > MAXQ){
        ERRBUF3("qtktref: index %u too large (assumed less than %d)", index, MAXQ);
        return(QE_INTINCON);
    }

    /*
     * get the high part of the ticket (index into queues array,
     *   offset by some arbitrary amount)
     * SANITY CHECK: be sure index + OFFSET fits into 16 bits as positive
     */
    high = (index + IOFFSET)&0x7fff;
    if (high != index + IOFFSET){
        ERRBUF3("qtktref: index %u too large (assumed less than %u)", index, 0x7fff - IOFFSET);
        return(QE_INTINCON);
    }

    /* $ 
    new sanity check: noncectr should never be zero
    */
    if (noncectr == 0){
        ERRBUF("qtktref: noncectr is somehow zero");
        return(QE_INTINCON);
    }

    /*
     * get the low part of the ticket (nonce)
     * SANITY CHECK: be sure nonce fits into 16 bits
     */
    low = (noncectr + NOFFSET) & 0xffff;
    
    /* $
    another new sanity check: noncectr can overflow.
    this might allow access to freed queues and break everything.
    */
    if (noncectr++ == 0){
        ERRBUF2("qtktref: too many tickets generated; noncectr overflowed (max %u)\n", noncectr-1);
        return(QE_INTINCON);
    }

    if (low != (noncectr + NOFFSET) || low == 0){
        ERRBUF2("qtktref: generation number too large (max %u)\n", 0xffff - NOFFSET);
        return(QE_INTINCON);
    }

    /* construct and return the ticket */
    return((QTICKET) ((high << 16) | low));
}

/*
 * check a ticket number and turn it into an index
 *
 * PARAMETERS:
 * QTICKET qno	queue ticket from the user
 * RETURNED:	
 * int			index from the ticket
 * ERRORS:	
 * QE_BADTICKET	queue ticket is invalid because:
 *				* index out of range [0 .. MAXQ)
 *				* index is for unused slot
 *				* nonce is of old queue
 *				(qe_errbuf has disambiguating string)
 * QE_INTINCON	queue is internally inconsistent beacuse:
 *				* exactly one of head, count is uninitialized
 *				* nonce is 0
 *				(qe_errbuf has disambiguating string)
 * EXCEPTIONS:	none
 */
static int readref(QTICKET qno)
{
    register unsigned index;	/* index of current queue */
    register QUEUE *q;		/* pointer to queue structure */

    /* get the index number and check it for validity */
    index = ((qno >> 16) & 0xffff) - IOFFSET;
    if (index >= MAXQ){
        ERRBUF3("readref: index %u exceeds %d", index, MAXQ);
        return(QE_BADTICKET);
    }
    if (queues[index] == NULL){
        ERRBUF2("readref: ticket refers to unused queue index %u",index);
        return(QE_BADTICKET);
    }

    /*
     * you have a valid index; now validate the nonce; note we
     * store the ticket in the queue, so just check that (same
     * thing)
     */
    if (queues[index]->ticket != qno){
        ERRBUF3("readref: ticket refers to old queue (new=%u, old=%u)", 
                ((queues[index]->ticket)&0xffff) - IOFFSET,
                (qno&0xffff) - NOFFSET);
        return(QE_BADTICKET);
    }

    /*
     * check for internal consistencies
     */
    if ((q = queues[index])->head < 0 || q->head >= MAXELT ||
        q->count < 0 || q->count > MAXELT){
        ERRBUF3("readref: internal inconsistency: head=%u,count=%u",
                    q->head, q->count);
        return(QE_INTINCON);
    }
    if (((q->ticket)&0xffff) == 0){
        ERRBUF("readref: internal inconsistency: nonce=0");
        return(QE_INTINCON);
    }

    /* all's well -- return index */
    return(index);
}

/*
 * create a new queue of given size
 *
 * PARAMETERS:	int size	amount of elements allowed in this queue
 * RETURNED:	QTICKET		token (if > 0); error number (if < 0)
 * ERRORS:	
 * QE_BADPARAM	parameter is invalid
 * QE_TOOMANYQS	too many queues allocated already
 * QE_NOROOM	no memory to allocate new queue
 *				(qe_errbuf has descriptive string)
 * EXCEPTIONS:	none
 */
QTICKET create_queue(int size)
{
    if (size<=0){
        ERRBUF2("create_queue: size %d is too small", size);
        return(QE_BADPARAM);
    } else if (size>MAXELT){
        ERRBUF2("create_queue: size %d is too large", size);
        return(QE_BADPARAM);
    }

    register int cur;	/* index of current queue */
    register int tkt;	/* new ticket for current queue */

    /* check for array full */
    for(cur = 0; cur < MAXQ; cur++)
        if (queues[cur] == NULL)
            break;
    if (cur == MAXQ){
        ERRBUF2("create_queue: too many queues (max %d)", MAXQ);
        return(QE_TOOMANYQS);
    }

    /* allocate a new queue */
    if ((queues[cur] = malloc(sizeof(QUEUE))) == NULL){
        ERRBUF("create_queue: malloc: couldn't create queue, no more memory");
        return(QE_NOROOM);
    }

    /* dynamically allocate the entire size of the queue */
    if ((queues[cur]->que = malloc(size*sizeof(QELT))) == NULL){
        free(queues[cur]);
        queues[cur] = NULL;
        ERRBUF("create_queue: malloc: couldn't allocate queue size, no more memory");
        return(QE_NOROOM);
    }

    /* generate ticket */
    if (QE_ISERROR(tkt = qtktref(cur))){
        /* error in ticket generation -- abend procedure */
        free(queues[cur]->que);
        (void) free(queues[cur]);
        queues[cur] = NULL;
        return(tkt);
    }

    /* now initialize queue entry */
    queues[cur]->head = queues[cur]->count = 0;
    queues[cur]->ticket = tkt;
    queues[cur]->size = size;

    return(tkt);
}

/*
 * delete an existing queue
 *
 * PARAMETERS:	QTICKET qno	ticket for the queue to be deleted
 * RETURNED:	int		error code
 * ERRORS:	
 * QE_BADPARAM	parameter refers to deleted, unallocated,
 *				or invalid queue (from readref()).
 * QE_INTINCON	queue is internally inconsistent (from
 *				readref()).
 * EXCEPTIONS:	none
 */
int delete_queue(QTICKET qno)
{
    register int cur;	/* index of current queue */

    /*
     * check that qno refers to an existing queue;
     * readref sets error code
     */
    if (QE_ISERROR(cur = readref(qno)))
        return(cur);

    /*
     * free the queue and reset the array element
     */
    free(queues[cur]->que);
    (void) free(queues[cur]);
    queues[cur] = NULL;

    return(QE_NONE);
}

/*
 * add an element to an existing queue
 *
 * PARAMETERS:	
 * QTICKET qno	ticket for the queue involved
 * QELT n		element to be appended
 * RETURNED:	int		error code
 * ERRORS:	
 * QE_BADPARAM	parameter refers to deleted, unallocated,
 *      		or invalid queue (from readref()).
 * QE_INTINCON	queue is internally inconsistent (from
 *				readref()).
 * QE_TOOFULL	queue has size elements and a new one can't
 *				be added
 * EXCEPTIONS:	none
 */
int put_on_queue(QTICKET qno, QELT n)
{
    register int cur;	/* index of current queue */
    register QUEUE *q;	/* pointer to queue structure */

    /*
     * check that qno refers to an existing queue;
     * readref sets error code
     */
    if (QE_ISERROR(cur = readref(qno)))
        return(cur);

    /*
     * add new element to tail of queue
     */
    q = queues[cur];
    if (q->count >= q->size){
        /* queue is full; give error */
        ERRBUF2("put_on_queue: queue full (max %d elts)", q->size);
        return(QE_TOOFULL);
    }
    /* append element to end */
    q->que[(q->head+q->count)%q->size] = n;
    /* one more in the queue */
    q->count++;

    return(QE_NONE);
}

/*
 * take an element off the front of an existing queue
 *
 * PARAMETERS:	QTICKET qno	ticket for the queue involved
 * RETURNED:	int		error code
 * ERRORS:	
 * QE_BADPARAM	bogus parameter because:
 *				* parameter refers to deleted, unallocated,
 *				  or invalid queue (from readref())
 *				* pointer points to NULL address for
 *				  returned element
 *				(qe_errbuf has descriptive string)
 * QE_INTINCON	queue is internally inconsistent (from
 *				readref()).
 * QE_EMPTY		queue has no elements so none can be retrieved
 * EXCEPTIONS:	none
 */
int take_off_queue(QTICKET qno)
{
    register int cur;	/* index of current queue */
    register QUEUE *q;	/* pointer to queue structure */
    register int n;		/* index of element to be returned */

    /*
     * check that qno refers to an existing queue;
     * readref sets error code
     */
    if (QE_ISERROR(cur = readref(qno)))
        return(cur);

    /*
     * now pop the element at the head of the queue
     */
    if ((q = queues[cur])->count == 0){
        /* it's empty */
        ERRBUF("take_off_queue: queue empty");
        return(QE_EMPTY);
    }
    /* get the last element */
    q->count--;
    n = q->head;
    q->head = (q->head + 1) % q->size;
    return(q->que[n]);

}

/********** D E B U G     D E B U G     D E B U G      D E B U G ************/
#ifdef DEBUG
/*
 * list elements of queue to stdout (DEBUGGING ONLY)
 *
 * PARAMETERS:	QTICKET qno	ticket for the queue to be listed
 * RETURNED:	int		error code
 * ERRORS:	QE_BADPARAM	parameter refers to deleted, unallocated,
 *				or invalid queue (from readref())
 * 		QE_INTINCON	queue is internally inconsistent (from
 *				readref()).
 * EXCEPTIONS:	none
 */
int list_queue(QTICKET qno)
{
    register int cur;	/* index of current queue */
    register int l;		/* index of queue elements */
    register int m;		/* index of last element in queue */
    register QUEUE *q;	/* pointer to queue structure */

    /*
     * check that qno refers to an existing queue;
     * readref sets error code
     */
    if (QE_ISERROR(cur = readref(qno)))
        return(cur);

    /*
     * list the queue's contents
     */
    /* print header (queue index and nonce) */
    q = queues[cur];
    printf("queue (index=%u, nonce=%u, count=%d, start=%d): ",
                cur, qno&0xffff, q->count, q->head);
    /* print the queue */
    if (q->count == 0)
        printf("empty");
    else{
        m = (q->head + q->count) % MAXELT;
        for(l = q->head; l != m; l = (l+1) % MAXELT)
            printf("%d ", q->que[l]);
    }
    putchar('\n');

    /* no error */
    return(QE_NONE);
}
#endif
