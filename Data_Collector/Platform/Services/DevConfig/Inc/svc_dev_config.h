#ifndef SVC_DEV_CONFIG_H
#define SVC_DEV_CONFIG_H

#include <stdint.h>

#if defined(DEBUG)
#define SVC_DEV_FEATURES_COMPILED_IN   (1u)
#else
#define SVC_DEV_FEATURES_COMPILED_IN   (0u)
#endif

typedef struct
{
    uint8_t trace_enabled;
    uint8_t runtime_stats_enabled;
    uint8_t verbose_log_enabled;
    uint8_t network_debug_enabled;
} svc_dev_config_t;

const svc_dev_config_t* SvcDevConfig_Get(void);

#endif
