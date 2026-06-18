#include "svc_telemetry.h"
#include "svc_telemetry_types.h"
#include "svc_telemetry_cfg.h"

#include "cmsis_os2.h"

#include <string.h>

static osMessageQueueId_t s_telemetryQueue = NULL;
static uint8_t s_isInitialized = 0u;

void SvcTelemetry_Init(void)
{
    if (s_isInitialized != 0u)
    {
        return;
    }

    s_telemetryQueue = osMessageQueueNew(
        SVC_TELEMETRY_QUEUE_DEPTH,
        sizeof(svc_telemetry_msg_t),
        NULL);

    if (s_telemetryQueue != NULL)
    {
        s_isInitialized = 1u;
    }
}

static svc_telemetry_result_t SvcTelemetry_MapQueuePutStatus(osStatus_t status)
{
    switch (status)
    {
        case osOK:
            return SVC_TELEMETRY_OK;

        case osErrorResource:
            return SVC_TELEMETRY_ERROR_QUEUE_FULL;

        case osErrorParameter:
            return SVC_TELEMETRY_ERROR_PARAMETER;

        case osErrorISR:
            return SVC_TELEMETRY_ERROR_ISR_CONTEXT;

        case osError:
        default:
            return SVC_TELEMETRY_ERROR_INTERNAL;
    }
}

static svc_telemetry_result_t SvcTelemetry_MapQueueGetStatus(osStatus_t status)
{
    switch (status)
    {
        case osOK:
            return SVC_TELEMETRY_OK;

        case osErrorTimeout:
            return SVC_TELEMETRY_ERROR_TIMEOUT;

        case osErrorResource:
            return SVC_TELEMETRY_ERROR_QUEUE_EMPTY;

        case osErrorParameter:
            return SVC_TELEMETRY_ERROR_PARAMETER;

        case osErrorISR:
            return SVC_TELEMETRY_ERROR_ISR_CONTEXT;

        case osError:
        default:
            return SVC_TELEMETRY_ERROR_INTERNAL;
    }
}

svc_telemetry_result_t SvcTelemetry_Publish(
    const svc_telemetry_msg_t *msg)
{
    osStatus_t status;

    if (msg == NULL)
    {
        return SVC_TELEMETRY_ERROR_NULL_PTR;
    }

    if ((s_isInitialized == 0u) || (s_telemetryQueue == NULL))
    {
        return SVC_TELEMETRY_ERROR_NOT_INITIALIZED;
    }

    status = osMessageQueuePut(
        s_telemetryQueue,
        msg,
        0u,
        0u);

    return SvcTelemetry_MapQueuePutStatus(status);
}

svc_telemetry_result_t SvcTelemetry_PublishMonitoring(
    const svc_telemetry_monitoring_t *data)
{
    svc_telemetry_msg_t msg;

    if (data == NULL)
    {
        return SVC_TELEMETRY_ERROR_NULL_PTR;
    }

    memset(&msg, 0, sizeof(msg));

    msg.type = SVC_TELEMETRY_MSG_MONITORING;
    msg.payload.monitoring = *data;

    return SvcTelemetry_Publish(&msg);
}

svc_telemetry_result_t SvcTelemetry_Receive(
    svc_telemetry_msg_t *msg,
    uint32_t timeout_ms)
{
    osStatus_t status;

    if (msg == NULL)
    {
        return SVC_TELEMETRY_ERROR_NULL_PTR;
    }

    if ((s_isInitialized == 0u) || (s_telemetryQueue == NULL))
    {
        return SVC_TELEMETRY_ERROR_NOT_INITIALIZED;
    }

    status = osMessageQueueGet(
        s_telemetryQueue,
        msg,
        NULL,
        timeout_ms);

    return SvcTelemetry_MapQueueGetStatus(status);
}
