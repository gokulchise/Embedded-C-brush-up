#include "identity.h"
static int private_state;
int *B_Private(void){return &private_state;}
int *B_Shared(void){return &shared;}
