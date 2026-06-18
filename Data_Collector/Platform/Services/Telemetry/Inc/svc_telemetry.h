#ifndef SVC_TELEMETRY_H
#define SVC_TELEMETRY_H

#include "svc_telemetry_types.h"

void SvcTelemetry_Init(void);

svc_telemetry_result_t SvcTelemetry_Publish(const svc_telemetry_msg_t *msg);

svc_telemetry_result_t SvcTelemetry_PublishMonitoring(const svc_telemetry_monitoring_t *data);


#endif
