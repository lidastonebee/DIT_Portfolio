# Κάνοντας compile το <foo>_test.c με μια υλοποίηση <foo>.c του
# συγκεκριμένου τύπου, παράγουμε ένα tets για την υλοποίηση αυτή.


# Υλοποιήσεις μέσω ADT Set: ADTPriorityQueue
# Χρειαζόμαστε και υλοποιήσεις για τα ADTSet και ADTVector
#
UsingADTSet_ADTPriorityQueue_test_OBJS = ADTPriorityQueue_test.o $(MODULES)/UsingADTSet/ADTPriorityQueue.o $(MODULES)/UsingAVL/ADTSet.o $(MODULES)/UsingDynamicArray/ADTVector.o
UsingADTSet_ADTDEPQ_test_OBJS = ADTDEPQ_test.o $(MODULES)/UsingADTSet/ADTDEPQ.o $(MODULES)/UsingAVL/ADTSet.o $(MODULES)/UsingDynamicArray/ADTVector.o
UsingADTDEPQ_ADTKPQ_test_OBJS = ADTKPQ_test.o $(MODULES)/UsingADTDEPQ/ADTKPQ.o $(MODULES)/UsingADTSet/ADTDEPQ.o $(MODULES)/UsingADTSet/ADTPriorityQueue.o $(MODULES)/UsingAVL/ADTSet.o $(MODULES)/UsingDynamicArray/ADTVector.o
UsingADTSet_ADTKPQ_test_OBJS = ADTKPQ_test.o $(MODULES)/UsingADTSet/ADTKPQ.o $(MODULES)/UsingAVL/ADTSet.o $(MODULES)/UsingDynamicArray/ADTVector.o
UsingHeap_ADTPriorityQueue_test_OBJS = ADTPriorityQueue_test.o $(MODULES)/UsingHeap/ADTPriorityQueue.o $(MODULES)/UsingDynamicArray/ADTVector.o
UsingADTPriorityQueue_ADTDEPQ_test_OBJS = ADTDEPQ_test.o $(MODULES)/UsingADTPriorityQueue/ADTDEPQ.o $(MODULES)/UsingHeap/ADTPriorityQueue.o $(MODULES)/UsingDynamicArray/ADTVector.o
UsingADTPriorityQueue_ADTKPQ_test_OBJS = ADTKPQ_test.o $(MODULES)/UsingADTDEPQ/ADTKPQ.o $(MODULES)/UsingADTPriorityQueue/ADTDEPQ.o $(MODULES)/UsingHeap/ADTPriorityQueue.o $(MODULES)/UsingDynamicArray/ADTVector.o

# Ο βασικός κορμός του Makefile
include ../common.mk