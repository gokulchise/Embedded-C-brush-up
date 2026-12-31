#include "monitor.h"

static uint32_t clock_now(void *ctx) { return *(uint32_t *)ctx; }

static bool safe(Node *n)
{
    int32_t v;
    return cache_get(&n->cache, clock_now, &n->now, n->config.freshness, &v)
           && v <= n->config.limit;
}

static void handle_event(void *ctx)
{
    Node *n = ctx;
    if (n->handled < UINT32_MAX) ++n->handled;
}

void Node_Init(Node *n)
{
    *n = (Node){.config = {100, 250, 800}};
}

bool Node_Config(Node *n, Config c)
{
    if (!configure(&n->config, c)) return false;
    n->relay = output(&n->control, safe(n));
    return true;
}

bool Node_Due(const Node *n)
{
    return !n->sampled || n->now - n->last_sample >= n->config.period;
}

/* Caller supplies ADC samples; the scheduler may use Node_Due to request them. */
bool Node_Sample(Node *n, uint16_t raw)
{
    int32_t v;
    n->sampled = true;
    n->last_sample = n->now;
    if (!convert(raw, &v)) {
        n->cache.valid = false;
        n->relay = output(&n->control, false);
        return false;
    }
    cache_put(&n->cache, v, clock_now, &n->now);
    n->relay = output(&n->control, safe(n));
    uint8_t frame[FRAME_SIZE];
    /* Preserve pending telemetry; new sample telemetry is dropped if busy. */
    if (encode(v, n->control.latched, frame, sizeof frame))
        (void)offer(&n->mail, frame);
    return true;
}

void Node_Command(Node *n, Command c)
{
    command(&n->control, c, safe(n));
    n->relay = output(&n->control, safe(n));
}

void Node_Poll(Node *n, uint32_t now)
{
    n->now = now;
    n->relay = output(&n->control, safe(n));
    (void)run(&n->events, 2, handle_event, n);
}
