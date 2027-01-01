#include "identity.h"
static int private_state;
int shared = 42;
int *A_Private(void){return &private_state;}
int *A_Shared(void){return &shared;}
