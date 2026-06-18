#ifndef SVC_TELEMETRY_TYPES_H
#define SVC_TELEMETRY_TYPES_H

#include <stdint.h>

typedef enum
{
    SVC_TELEMETRY_MSG_MONITORING = 0u,
    SVC_TELEMETRY_MSG_SENSOR     = 1u,
    SVC_TELEMETRY_MSG_FAULT      = 2u
} svc_telemetry_msg_type_t;

typedef enum
{
    SVC_TELEMETRY_OK = 0u,

    SVC_TELEMETRY_ERROR_NULL_PTR,
    SVC_TELEMETRY_ERROR_NOT_INITIALIZED,

    SVC_TELEMETRY_ERROR_TIMEOUT,
    SVC_TELEMETRY_ERROR_QUEUE_EMPTY,
	SVC_TELEMETRY_ERROR_QUEUE_FULL,

    SVC_TELEMETRY_ERROR_PARAMETER,
    SVC_TELEMETRY_ERROR_ISR_CONTEXT,
    SVC_TELEMETRY_ERROR_INTERNAL,
    SVC_TELEMETRY_ERROR_SAFETY

} svc_telemetry_result_t;

typedef struct
{
    uint32_t timestamp_ms;
    uint32_t heap_free;
    uint32_t heap_min_ever;
    uint8_t  link_up;
    uint8_t  reserved[3];
} svc_telemetry_monitoring_t;

typedef struct
{
    svc_telemetry_msg_type_t type;

    union
    {
        svc_telemetry_monitoring_t monitoring;
    } payload;

} svc_telemetry_msg_t;

#endif
