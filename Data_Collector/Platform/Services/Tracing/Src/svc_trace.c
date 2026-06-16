#include "svc_trace.h"
#include "svc_dev_config.h"

#if (SVC_DEV_FEATURES_COMPILED_IN == 1u)
#include "trcRecorder.h"
#endif

static uint8_t s_trace_enabled = 0u;

void SvcTrace_Init(void)
{
    const svc_dev_config_t* dev_cfg = SvcDevConfig_Get();

    s_trace_enabled = 0u;

#if (SVC_DEV_FEATURES_COMPILED_IN == 1u)
    if (dev_cfg->trace_enabled != 0u)
    {
        if (xTraceInitialize() == TRC_SUCCESS)
        {
            if (xTraceEnable(TRC_START) == TRC_SUCCESS)
            {
                s_trace_enabled = 1u;
            }
        }
    }
#endif
}
