
#ifndef DSP_Amplifier_APP_H
#define DSP_Amplifier_APP_H

#include "NeonAppInterface.h"

#ifdef	__cplusplus
extern "C" {
#endif

#define DSP_Amplifier_MIN  0
#define DSP_Amplifier_MAX  255

#define APP_TOPIC_NAME "DSP_Amplifier"
#define DEVICE_TYPE_WITH_UNDERLINE_UPPER "DSP_Amplifier"

int DSP_Amplifier_Do_Report(bool report_via_websocket, bool report_via_mqtt);

int Process_DSP_Amplifier_APP_Incoming_JSON_POST_Msg(App_Interface_Protocol protocol, cJSON *in_json);
int Process_DSP_Amplifier_APP_Incoming_JSON_GET_Msg(App_Interface_Protocol protocol, cJSON *in_json, cJSON *rsp_json);

#ifdef  __cplusplus
}
#endif // __cplusplus

#endif //DSP_Amplifier_APP_H