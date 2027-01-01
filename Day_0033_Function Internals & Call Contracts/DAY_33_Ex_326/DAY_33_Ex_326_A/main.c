#include "command.h"
#include "check.h"
int main(void)
{
    Motor m={0};
    CHECK(Dispatch(&m,(Command){CMD_START,{.none=0}})==INVALID_STATE);
    CHECK(!m.running&&m.speed==0);
    CHECK(Dispatch(&m,(Command){CMD_CONFIG,{.rpm=1200}})==OK);
    CHECK(Dispatch(&m,(Command){CMD_START,{.none=0}})==OK);
    printf("RUNNING at %u RPM\n",m.speed);
    CHECK(Dispatch(&m,(Command){CMD_CONFIG,{.rpm=500}})==INVALID_STATE);
    CHECK(m.running&&m.speed==1200);
    CHECK(Dispatch(&m,(Command){CMD_STOP,{.none=0}})==OK);
    CHECK(Dispatch(&m,(Command){CMD_CONFIG,{.rpm=0}})==INVALID_VALUE);
    CHECK(!m.running&&m.speed==1200);
    CHECK(Dispatch(&m,(Command){CMD_COUNT,{.none=0}})==INVALID_COMMAND);
    CHECK(Dispatch(&m,(Command){(CommandId)-1,{.none=0}})==INVALID_COMMAND);
    CHECK(Dispatch(NULL,(Command){CMD_STOP,{.none=0}})==INVALID_ARGUMENT);
    CHECK(Dispatch(&m,(Command){CMD_CONFIG,{.rpm=3000}})==OK);
    CHECK(Dispatch(&m,(Command){CMD_CONFIG,{.rpm=3001}})==INVALID_VALUE);
    CHECK(m.speed==3000&&!m.running);
    puts("Typed commands and transactional state: PASS");return 0;
}
