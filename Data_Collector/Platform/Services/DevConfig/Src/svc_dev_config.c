#include "svc_dev_config.h"

static const svc_dev_config_t s_dev_config =
{
#if (SVC_DEV_FEATURES_COMPILED_IN == 1u)

    .trace_enabled         = 1u,
    .runtime_stats_enabled = 1u,
    .verbose_log_enabled   = 1u,
    .network_debug_enabled = 1u

#else

    .trace_enabled         = 0u,
    .runtime_stats_enabled = 0u,
    .verbose_log_enabled   = 0u,
    .network_debug_enabled = 0u

#endif
};

const svc_dev_config_t* SvcDevConfig_Get(void)
{
    return &s_dev_config;
}
