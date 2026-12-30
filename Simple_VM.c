#include <stdio.h>
#include <stdlib.h>
#define STACK_MAX 256

typedef enum /*defines objecct type*/
{
    OBJ_INT,
    OBJ_PAIRS
} ObjType;

typedef struct sObject /*TAGGED union to define the object?*/
{
    ObjType type;

    union
    {
        int value;

        struct
        {
            struct sObject* heads;
            struct sObject* tails;
        };
    };
}Object;

typedef struct 
{
    Object* stack[STACK_MAX];
    int stackSize;
}VM;

VM* VM_init()  /*initializes the VM*/
{
    VM* vm = malloc(sizeof(VM));
    vm->stackSize = 0;
    return vm;
}

void push(VM* vm, Object* value) /*defines pushing, adding object to the top of the stack*/
{
    if (vm->stackSize >= STACK_MAX)
    {
        printf("STACK OVEERFLOW!!\n");
        abort();
    }
    vm->stack[vm->stackSize++] = value;
}

Object* pop(VM* vm) /*defines popping, grabbing the top most object of the stack*/
{
    if (vm->stackSize <= 0)
    {
        printf("STACK UNDERFLOW!!\n");
        abort();
    }
    return vm->stack[--vm->stackSize];
}

Object* CreateObj(VM* vm, ObjType type)
{
    Object* object = malloc(sizeof(Object));
    object->type = type;
    return object;
}

void pushInt(VM* vm, int Integer)
{
    Object* intObj = CreateObj(vm, OBJ_INT);
    intObj->value = Integer;
    push(vm, intObj);
}
Object* pushPair(VM* vm)
{
    Object* pairObj = CreateObj(vm, OBJ_PAIRS);
    pairObj->tails = pop(vm); /*tails is popped first to preserve the order of the stack*/
    pairObj->heads = pop(vm); /*because popping is done from the top of the stack.*/

    push(vm, pairObj);
    return pairObj;
}

void printObj(Object* obj)
{
    switch (obj->type)
    {
        case OBJ_INT:
            printf("%d", obj->value);   
            break;
        case OBJ_PAIRS:
            printf("(");
            printObj(obj->heads);
            printf(", ");
            printObj(obj->tails);
            printf(")");
    }
}

int main()
{
    VM* vm = VM_init();

    pushInt(vm, 1);
    pushInt(vm, 2);
    pushPair(vm);
    
    pushInt(vm, 3);
    pushPair(vm);

    pushInt(vm, 4);

    Object* pop_1 = pop(vm);
    Object* pop_2 = pop(vm);

    printObj(pop_1);
    printf("\n");
    printObj(pop_2);

    /*the free below frees the VM and the stack but not the object it created, which stays in the heap*/
    /*we'll need a garbage collector to do that (working on it)*/
    free(vm);

    return 0;
}