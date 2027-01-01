#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum { CAP = 3, IDS = 4, EVENTS = 8, STEPS = 6 };
typedef struct { unsigned a[CAP]; size_t len; } Registry;
static size_t find(const Registry *s, unsigned id)
{
    for (size_t i = 0; i < s->len; ++i)
        if (s->a[i] == id) return i;
    return s->len;
}
static bool add_id(Registry *s, unsigned id)
{
    if (s->len == CAP || find(s, id) != s->len) return false;
    s->a[s->len++] = id;
    return true;
}
static bool remove_id(Registry *s, unsigned id)
{
    size_t p = find(s, id);
    if (p == s->len) return false;
    for (size_t i = p + 1; i < s->len; ++i)
        s->a[i-1] = s->a[i];
    --s->len;
    return true;
}
// Independent model: membership flags plus insertion ranks.
typedef struct { unsigned rank[IDS]; unsigned next; } Model;
static bool model_event(Model *m, unsigned id, bool adding)
{
    unsigned used = 0;
    for (size_t i = 0; i < IDS; ++i) used += m->rank[i] != 0;
    if (adding) {
        if (m->rank[id] || used == CAP) return false;
        m->rank[id] = ++m->next;
    } else {
        if (!m->rank[id]) return false;
        m->rank[id] = 0;
     }
     return true;
}
static void verify(const Registry *s, const Model *m)
{
    size_t n = 0;
    for (unsigned id = 0; id < IDS; ++id) {
        size_t p = find(s, id);
        assert((p < s->len) == (m->rank[id] != 0));
        if (m->rank[id]) {
            size_t earlier = 0;
            for (unsigned j = 0; j < IDS; ++j)
                earlier += m->rank[j] && m->rank[j] < m->rank[id];
            assert(p == earlier);
            ++n;
        }
    }
    assert(n == s->len && n <= CAP);
}
int main(void)
{
    unsigned histories = 1;
    for (unsigned i = 0; i < STEPS; ++i) histories *= EVENTS;
    for (unsigned h = 0; h < histories; ++h) {
        Registry s = {0};
        Model m = {0};
        unsigned events = h;
        for (unsigned step = 0; step < STEPS; ++step) {
            unsigned e = events % EVENTS;
            events /= EVENTS;
            unsigned id = e % IDS;
            bool adding = e < IDS;
            bool ok = adding ? add_id(&s, id) : remove_id(&s, id);
            assert(ok == model_event(&m, id, adding));
            verify(&s, &m);
        }
    }
    printf("%u histories, %u transitions passed.\n",
           histories, histories * STEPS);
    return 0;
}
