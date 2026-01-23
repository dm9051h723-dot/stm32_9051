
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "time.h"

#include "lwip/sockets.h"
#include "lwip/ip_addr.h"

#include "NeonRTOS.h"

#include "cJSON/cJSON.h"

#include "HTTPd/HTTPd.h"

#include "GPIO/GPIO.h"
#include "PWM/PWM.h"

#include "NeonAppInterface.h"

#include "DSP_Amplifier_API.h"
#include "DSP_Amplifier_APP.h"
#include "DSP_UART_Test.h"

int DSP_Amplifier_Get_All_LED_Status(cJSON *pcjson)
{
	cJSON * pSubJson_individual_lst = cJSON_CreateArray();
	if (NULL == pSubJson_individual_lst)
	{
		return -1;
	}
        
        cJSON_AddNumberToObject(pcjson, "num_of_zones", MAX_NUM_OF_DSP_AMP_SW);
	cJSON_AddItemToObject(pcjson, "all_zone_status", pSubJson_individual_lst);
	
	cJSON * pSubJson_individual[MAX_NUM_OF_DSP_AMP_SW];
		
	for (uint8_t i = 0; i < MAX_NUM_OF_DSP_AMP_SW; i++)
	{
		pSubJson_individual[i] = cJSON_CreateObject();
		if (NULL == pSubJson_individual[i])
		{
			return -1;
		}
		cJSON_AddItemToArray(pSubJson_individual_lst, pSubJson_individual[i]);
		cJSON_AddNumberToObject(pSubJson_individual[i], "zone_index", i);
		cJSON_AddNumberToObject(pSubJson_individual[i], "volume", All_Amplifier_Status[i].volume);
	}
	
	return 0;
}

int DSP_Amplifier_CGI_Root(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;
    
    int status = HTTPD_CGI_DONE;
    
    if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_GET)
    {
            cJSON* rsp_json = cJSON_CreateObject();
            if(rsp_json==NULL)
            {
                  return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            
            DSP_Amplifier_Get_All_LED_Status(rsp_json);
            
            status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else{
            status = HTTPd_Send_CGI_Response(connData, 404, "txt", NULL, 0);
    }
    
    return status;
}

int DSP_Amplifier_CGI_Amplifier_Num(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;
    
    int status = HTTPD_CGI_DONE;
    
    if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_GET)
    {
            cJSON* rsp_json = cJSON_CreateObject();
            if(rsp_json==NULL)
            {
                  return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            
            cJSON_AddNumberToObject(rsp_json, "num_of_zones", MAX_NUM_OF_DSP_AMP_SW);
            
            status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else{
            status = HTTPd_Send_CGI_Response(connData, 404, "txt", NULL, 0);
    }
    
    return status;
}

int DSP_Amplifier_CGI_Amplifier_Any_Number(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;
    
    int zone_index;
    
    const char* req_url = HTTPd_Get_CGI_Request_URL(connData);
    const char *rest = NULL;      // 指向 "/DSP_Amplifier/" 之後的位置

    if (HTTPd_CGI_PathStartsWith(req_url, "/DSP_Amplifier/", &rest)<0)
    {
        return HTTPD_CGI_NOTFOUND;
    }

    zone_index = HTTPd_CGI_ParseUint(rest);
    
    if(zone_index<0 || zone_index>=MAX_NUM_OF_DSP_AMP_SW)
    {
            return HTTPD_CGI_NOTFOUND;
    }
    
    int status = HTTPD_CGI_DONE;
    
    if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_POST)
    {
            const uint8_t* req_data = HTTPd_Get_CGI_Request_Data(connData);
            if(req_data==NULL)
            {
                    return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
            }
            
            cJSON* req_json = cJSON_Parse((const char*)req_data);
            if (req_json==NULL)
            {
                    return HTTPd_Send_CGI_Response(connData, 422, "txt", NULL, 0);
            }
            
            uint8_t volume = 0;
            
            cJSON* c_volume = NULL;

            c_volume = cJSON_GetObjectItem(req_json, "volume");
            if (c_volume == NULL)
            {
                    cJSON_Delete(req_json);
                    return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
            }
        
            if(c_volume->type == cJSON_Number)
            {
                    volume = c_volume->valueint;
            }
            else{
                    cJSON_Delete(req_json);
                    return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
            }
            
            cJSON_Delete(req_json);
            
            cJSON* rsp_json = cJSON_CreateObject();
            if(rsp_json==NULL)
            {
                    return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            
            DSP_Amplifier_Set_Zone_Volume(zone_index, volume);
            
            cJSON_AddNumberToObject(rsp_json, "zone_index", zone_index);
            cJSON_AddNumberToObject(rsp_json, "volume", volume);
            
            status = HTTPd_Send_CGI_JSON_Response(connData, 201, rsp_json, true);
    }
    else if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_GET)
    {
            cJSON* rsp_json = cJSON_CreateObject();
            if(rsp_json==NULL)
            {
                  return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            
            cJSON_AddNumberToObject(rsp_json, "zone_index", zone_index);
            cJSON_AddNumberToObject(rsp_json, "volume", All_Amplifier_Status[zone_index].volume);
            
            status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else{
            status = HTTPd_Send_CGI_Response(connData, 404, "txt", NULL, 0);
    }
    
    return status;
}

int DSP_Amplifier_CGI_Amplifier_Volume_Any_Number(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    int zone_index;

    const char* req_url = HTTPd_Get_CGI_Request_URL(connData);
    const char *rest = NULL;      // 指向 "/DSP_Amplifier/" 之後的位置

    if (HTTPd_CGI_PathStartsWith(req_url, "/DSP_Amplifier/", &rest)<0)
    {
        return HTTPD_CGI_NOTFOUND;
    }

    zone_index = HTTPd_CGI_ParseUint(rest);

    if(zone_index<0 || zone_index>=MAX_NUM_OF_DSP_AMP_SW)
    {
            return HTTPD_CGI_NOTFOUND;
    }

    int status = HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_POST)
    {
            const uint8_t* req_data = HTTPd_Get_CGI_Request_Data(connData);
            if(req_data==NULL)
            {
                    return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
            }

            cJSON* req_json = cJSON_Parse((const char*)req_data);
            if (req_json==NULL)
            {
                    return HTTPd_Send_CGI_Response(connData, 422, "txt", NULL, 0);
            }

            cJSON* c_volume = cJSON_GetObjectItem(req_json, "volume");
            if (c_volume == NULL)
            {
                    cJSON_Delete(req_json);
                    return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
            }

            uint8_t volume = 0;

            if(c_volume->type == cJSON_Number)
            {
                    volume = c_volume->valueint;
            }
            else{
                    cJSON_Delete(req_json);
                    return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
            }

            cJSON_Delete(req_json);

            cJSON* rsp_json = cJSON_CreateObject();
            if(rsp_json==NULL)
            {
                    return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }

            DSP_Amplifier_Set_Zone_Volume(zone_index, volume);

            cJSON_AddNumberToObject(rsp_json, "zone_index", zone_index);
            cJSON_AddNumberToObject(rsp_json, "volume", volume);

            status = HTTPd_Send_CGI_JSON_Response(connData, 201, rsp_json, true);
    }
    else if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_GET)
    {
            cJSON* rsp_json = cJSON_CreateObject();
            if(rsp_json==NULL)
            {
                  return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }

            cJSON_AddNumberToObject(rsp_json, "zone_index", zone_index);
            cJSON_AddNumberToObject(rsp_json, "volume", All_Amplifier_Status[zone_index].volume);

            status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else{
            status = HTTPd_Send_CGI_Response(connData, 404, "txt", NULL, 0);
    }

    return status;
}

//---------------------------------------------------------------------------------------------------------
// Power 控制 CGI Handler
// GET  /DSP/Power - 取得電源狀態
// POST /DSP/Power - 設定電源狀態 { "power": true/false }
//---------------------------------------------------------------------------------------------------------
int DSP_Amplifier_CGI_Power(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    int status = HTTPD_CGI_DONE;

    UART_Printf("[DSP_APP] /DSP/Power request received\n");

    if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_POST)
    {
        /* POST: 設定電源狀態 */
        const uint8_t* req_data = HTTPd_Get_CGI_Request_Data(connData);
        if(req_data==NULL)
        {
            UART_Printf("[DSP_APP] /DSP/Power POST - no data\n");
            return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
        }

        UART_Printf("[DSP_APP] /DSP/Power POST data: %s\n", req_data);

        cJSON* req_json = cJSON_Parse((const char*)req_data);
        if (req_json==NULL)
        {
            UART_Printf("[DSP_APP] /DSP/Power POST - JSON parse error\n");
            return HTTPd_Send_CGI_Response(connData, 422, "txt", NULL, 0);
        }

        cJSON* c_power = cJSON_GetObjectItem(req_json, "power");
        if (c_power == NULL)
        {
            cJSON_Delete(req_json);
            UART_Printf("[DSP_APP] /DSP/Power POST - missing 'power' field\n");
            return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
        }

        /* 解析 power 值 (支援 boolean 或 number) */
        DSP_PowerState new_state;
        if (c_power->type == cJSON_True)
        {
            new_state = DSP_POWER_ON;
        }
        else if (c_power->type == cJSON_False)
        {
            new_state = DSP_POWER_OFF;
        }
        else if (c_power->type == cJSON_Number)
        {
            new_state = (c_power->valueint != 0) ? DSP_POWER_ON : DSP_POWER_OFF;
        }
        else
        {
            cJSON_Delete(req_json);
            UART_Printf("[DSP_APP] /DSP/Power POST - invalid 'power' type\n");
            return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
        }

        cJSON_Delete(req_json);

        /* 呼叫 API 設定電源狀態 */
        int result = DSP_Amplifier_Set_Power(new_state);

        /* 建立回應 JSON */
        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json==NULL)
        {
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }

        cJSON_AddBoolToObject(rsp_json, "power", DSP_Amplifier_Get_Power() == DSP_POWER_ON);
        cJSON_AddNumberToObject(rsp_json, "result", result);

        UART_Printf("[DSP_APP] /DSP/Power POST - power=%d, result=%d\n",
                   DSP_Amplifier_Get_Power(), result);

        status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else if(HTTPd_Get_CGI_Request_Type(connData)==HTTPd_Method_GET)
    {
        /* GET: 取得電源狀態 */
        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json==NULL)
        {
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }

        cJSON_AddBoolToObject(rsp_json, "power", DSP_Amplifier_Get_Power() == DSP_POWER_ON);

        UART_Printf("[DSP_APP] /DSP/Power GET - power=%d\n", DSP_Amplifier_Get_Power());

        status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else
    {
        status = HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    return status;
}

//---------------------------------------------------------------------------------------------------------
// Input 控制 CGI Handler
// GET  /DSP/Input       - 取得所有 Input Channel 狀態
// GET  /DSP/Input/{ch}  - 取得指定 Input Channel 狀態
// POST /DSP/Input/{ch}  - 設定指定 Input Channel { "mode": 1/2, "trim": -24~6, "enabled": true/false }
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 將 Input Channel 狀態轉為 JSON
 */
static void InputChannel_ToJSON(cJSON* json, const DSP_InputChannelStatus* ch)
{
    cJSON_AddNumberToObject(json, "channel", ch->channel);
    cJSON_AddNumberToObject(json, "mode", ch->mode);
    cJSON_AddNumberToObject(json, "trim", ch->trim_dB);
    cJSON_AddBoolToObject(json, "enabled", ch->enabled);

    /* 加入 channel 名稱 */
    if (ch->channel < 8)
    {
        char name[16];
        snprintf(name, sizeof(name), "Analog %d", ch->channel + 1);
        cJSON_AddStringToObject(json, "name", name);
    }
    else
    {
        char name[16];
        snprintf(name, sizeof(name), "Digital %d", ch->channel + 1);
        cJSON_AddStringToObject(json, "name", name);
    }
}

/**
 * @brief GET /DSP/Input - 取得所有 Input Channel 狀態
 */
int DSP_Amplifier_CGI_Input_All(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_GET)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    UART_Printf("[DSP_APP] /DSP/Input GET all\n");

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json==NULL)
    {
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }

    cJSON_AddNumberToObject(rsp_json, "count", MAX_INPUT_CHANNELS);

    cJSON* channels_arr = cJSON_CreateArray();
    if(channels_arr==NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    cJSON_AddItemToObject(rsp_json, "channels", channels_arr);

    for(uint8_t i = 0; i < MAX_INPUT_CHANNELS; i++)
    {
        const DSP_InputChannelStatus* ch = DSP_Amplifier_Get_Input(i);
        if(ch != NULL)
        {
            cJSON* ch_json = cJSON_CreateObject();
            if(ch_json != NULL)
            {
                InputChannel_ToJSON(ch_json, ch);
                cJSON_AddItemToArray(channels_arr, ch_json);
            }
        }
    }

    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

/**
 * @brief GET/POST /DSP/Input/{ch} - 取得或設定指定 Input Channel
 */
int DSP_Amplifier_CGI_Input_Channel(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    /* 解析 URL 中的 channel number */
    const char* req_url = HTTPd_Get_CGI_Request_URL(connData);
    const char *rest = NULL;

    if (HTTPd_CGI_PathStartsWith(req_url, "/DSP/Input/", &rest) < 0)
    {
        return HTTPD_CGI_NOTFOUND;
    }

    int channel = HTTPd_CGI_ParseUint(rest);
    if(channel < 0 || channel >= MAX_INPUT_CHANNELS)
    {
        UART_Printf("[DSP_APP] /DSP/Input/%d - invalid channel\n", channel);
        return HTTPD_CGI_NOTFOUND;
    }

    int status = HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) == HTTPd_Method_POST)
    {
        /* POST: 設定 Input Channel */
        const uint8_t* req_data = HTTPd_Get_CGI_Request_Data(connData);
        if(req_data == NULL)
        {
            UART_Printf("[DSP_APP] /DSP/Input/%d POST - no data\n", channel);
            return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
        }

        UART_Printf("[DSP_APP] /DSP/Input/%d POST data: %s\n", channel, req_data);

        cJSON* req_json = cJSON_Parse((const char*)req_data);
        if(req_json == NULL)
        {
            UART_Printf("[DSP_APP] /DSP/Input/%d POST - JSON parse error\n", channel);
            return HTTPd_Send_CGI_Response(connData, 422, "txt", NULL, 0);
        }

        /* 取得目前狀態作為預設值 */
        const DSP_InputChannelStatus* current = DSP_Amplifier_Get_Input(channel);
        DSP_InputMode mode = current->mode;
        double trim_dB = current->trim_dB;
        uint8_t enabled = current->enabled;

        /* 解析 JSON 欄位 (可選) */
        cJSON* c_mode = cJSON_GetObjectItem(req_json, "mode");
        if(c_mode != NULL && c_mode->type == cJSON_Number)
        {
            mode = (c_mode->valueint == 1) ? INPUT_MODE_MONO : INPUT_MODE_STEREO;
        }

        cJSON* c_trim = cJSON_GetObjectItem(req_json, "trim");
        if(c_trim != NULL && c_trim->type == cJSON_Number)
        {
            trim_dB = c_trim->valuedouble;
        }

        cJSON* c_enabled = cJSON_GetObjectItem(req_json, "enabled");
        if(c_enabled != NULL)
        {
            if(c_enabled->type == cJSON_True)
                enabled = 1;
            else if(c_enabled->type == cJSON_False)
                enabled = 0;
            else if(c_enabled->type == cJSON_Number)
                enabled = (c_enabled->valueint != 0) ? 1 : 0;
        }

        cJSON_Delete(req_json);

        /* 呼叫 API 設定 */
        int result = DSP_Amplifier_Set_Input(channel, mode, trim_dB, enabled);

        /* 建立回應 */
        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json == NULL)
        {
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }

        const DSP_InputChannelStatus* updated = DSP_Amplifier_Get_Input(channel);
        InputChannel_ToJSON(rsp_json, updated);
        cJSON_AddNumberToObject(rsp_json, "result", result);

        status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else if(HTTPd_Get_CGI_Request_Type(connData) == HTTPd_Method_GET)
    {
        /* GET: 取得 Input Channel 狀態 */
        UART_Printf("[DSP_APP] /DSP/Input/%d GET\n", channel);

        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json == NULL)
        {
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }

        const DSP_InputChannelStatus* ch = DSP_Amplifier_Get_Input(channel);
        InputChannel_ToJSON(rsp_json, ch);

        status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else
    {
        status = HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    return status;
}

//---------------------------------------------------------------------------------------------------------
// Zone 控制 CGI Handler
// GET  /DSP/Zone       - 取得所有 Zone 狀態
// GET  /DSP/Zone/{z}   - 取得指定 Zone 狀態
// POST /DSP/Zone/{z}   - 設定指定 Zone
//      { "mode": 1/2, "volume": 0-100, "enabled": true/false, "inputSels": 0xFFFF, "outputSels": 0x3FF }
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 將 Zone 狀態轉為 JSON
 */
static void Zone_ToJSON(cJSON* json, const DSP_ZoneStatus* z)
{
    cJSON_AddNumberToObject(json, "zone", z->zone);
    cJSON_AddNumberToObject(json, "mode", z->mode);
    cJSON_AddNumberToObject(json, "volume", z->volume);
    cJSON_AddBoolToObject(json, "enabled", z->enabled);
    cJSON_AddNumberToObject(json, "inputSels", z->inputSels);
    cJSON_AddNumberToObject(json, "outputSels", z->outputSels);

    /* 加入 zone 名稱 */
    char name[16];
    snprintf(name, sizeof(name), "Zone %d", z->zone + 1);
    cJSON_AddStringToObject(json, "name", name);
}

/**
 * @brief GET /DSP/Zone - 取得所有 Zone 狀態
 */
int DSP_Amplifier_CGI_Zone_All(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_GET)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    UART_Printf("[DSP_APP] /DSP/Zone GET all\n");

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json==NULL)
    {
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }

    cJSON_AddNumberToObject(rsp_json, "count", MAX_ZONES);

    cJSON* zones_arr = cJSON_CreateArray();
    if(zones_arr==NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    cJSON_AddItemToObject(rsp_json, "zones", zones_arr);

    for(uint8_t i = 0; i < MAX_ZONES; i++)
    {
        const DSP_ZoneStatus* z = DSP_Amplifier_Get_Zone(i);
        if(z != NULL)
        {
            cJSON* z_json = cJSON_CreateObject();
            if(z_json != NULL)
            {
                Zone_ToJSON(z_json, z);
                cJSON_AddItemToArray(zones_arr, z_json);
            }
        }
    }

    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

/**
 * @brief GET/POST /DSP/Zone/{z} - 取得或設定指定 Zone
 */
int DSP_Amplifier_CGI_Zone_Single(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    /* 解析 URL 中的 zone number */
    const char* req_url = HTTPd_Get_CGI_Request_URL(connData);
    const char *rest = NULL;

    if (HTTPd_CGI_PathStartsWith(req_url, "/DSP/Zone/", &rest) < 0)
    {
        return HTTPD_CGI_NOTFOUND;
    }

    int zone = HTTPd_CGI_ParseUint(rest);
    if(zone < 0 || zone >= MAX_ZONES)
    {
        UART_Printf("[DSP_APP] /DSP/Zone/%d - invalid zone\n", zone);
        return HTTPD_CGI_NOTFOUND;
    }

    int status = HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) == HTTPd_Method_POST)
    {
        /* POST: 設定 Zone */
        const uint8_t* req_data = HTTPd_Get_CGI_Request_Data(connData);
        if(req_data == NULL)
        {
            UART_Printf("[DSP_APP] /DSP/Zone/%d POST - no data\n", zone);
            return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);
        }

        UART_Printf("[DSP_APP] /DSP/Zone/%d POST data: %s\n", zone, req_data);

        cJSON* req_json = cJSON_Parse((const char*)req_data);
        if(req_json == NULL)
        {
            UART_Printf("[DSP_APP] /DSP/Zone/%d POST - JSON parse error\n", zone);
            return HTTPd_Send_CGI_Response(connData, 422, "txt", NULL, 0);
        }

        /* 取得目前狀態作為預設值 */
        const DSP_ZoneStatus* current = DSP_Amplifier_Get_Zone(zone);
        uint8_t mode = current->mode;
        uint8_t volume = current->volume;
        uint8_t enabled = current->enabled;
        uint16_t inputSels = current->inputSels;
        uint16_t outputSels = current->outputSels;

        /* 解析 JSON 欄位 (可選) */
        cJSON* c_mode = cJSON_GetObjectItem(req_json, "mode");
        if(c_mode != NULL && c_mode->type == cJSON_Number)
        {
            mode = (uint8_t)c_mode->valueint;
        }

        cJSON* c_volume = cJSON_GetObjectItem(req_json, "volume");
        if(c_volume != NULL && c_volume->type == cJSON_Number)
        {
            volume = (uint8_t)c_volume->valueint;
        }

        cJSON* c_enabled = cJSON_GetObjectItem(req_json, "enabled");
        if(c_enabled != NULL)
        {
            if(c_enabled->type == cJSON_True)
                enabled = 1;
            else if(c_enabled->type == cJSON_False)
                enabled = 0;
            else if(c_enabled->type == cJSON_Number)
                enabled = (c_enabled->valueint != 0) ? 1 : 0;
        }

        cJSON* c_inputSels = cJSON_GetObjectItem(req_json, "inputSels");
        if(c_inputSels != NULL && c_inputSels->type == cJSON_Number)
        {
            inputSels = (uint16_t)c_inputSels->valueint;
        }

        cJSON* c_outputSels = cJSON_GetObjectItem(req_json, "outputSels");
        if(c_outputSels != NULL && c_outputSels->type == cJSON_Number)
        {
            outputSels = (uint16_t)c_outputSels->valueint;
        }

        cJSON_Delete(req_json);

        /* 呼叫 API 設定 */
        int result = DSP_Amplifier_Set_Zone(zone, mode, volume, enabled, inputSels, outputSels);

        /* 建立回應 */
        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json == NULL)
        {
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }

        const DSP_ZoneStatus* updated = DSP_Amplifier_Get_Zone(zone);
        Zone_ToJSON(rsp_json, updated);
        cJSON_AddNumberToObject(rsp_json, "result", result);

        status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else if(HTTPd_Get_CGI_Request_Type(connData) == HTTPd_Method_GET)
    {
        /* GET: 取得 Zone 狀態 */
        UART_Printf("[DSP_APP] /DSP/Zone/%d GET\n", zone);

        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json == NULL)
        {
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }

        const DSP_ZoneStatus* z = DSP_Amplifier_Get_Zone(zone);
        Zone_ToJSON(rsp_json, z);

        status = HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }
    else
    {
        status = HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    return status;
}

//---------------------------------------------------------------------------------------------------------
// Output 控制 CGI Handler
// GET  /DSP/Output       - 取得所有 Output 狀態
// GET  /DSP/Output/{ch}  - 取得指定 Output 狀態
// POST /DSP/Output/{ch}  - 設定指定 Output 完整參數
// POST /DSP/Output/{ch}/Trim - 設定 Trim
// POST /DSP/Output/{ch}/Delay - 設定 Delay
// POST /DSP/Output/{ch}/Polarity - 設定 Polarity
// POST /DSP/Output/{ch}/PinkNoise - 設定 Pink Noise
// POST /DSP/Output/{ch}/Limiter - 設定 Limiter
// POST /DSP/Output/{ch}/HighPass - 設定 HighPass
// POST /DSP/Output/{ch}/LowPass - 設定 LowPass
// POST /DSP/Output/{ch}/EQ/{eq} - 設定 EQ Band
//---------------------------------------------------------------------------------------------------------

/**
 * @brief 將 Output 狀態轉為 JSON
 */
static bool Output_ToJSON(cJSON* json, const DSP_OutputStatus* out)
{
    cJSON_AddNumberToObject(json, "channel", out->channel);
    cJSON_AddNumberToObject(json, "mode", out->mode);
    cJSON_AddBoolToObject(json, "enabled", out->enabled);
    cJSON_AddNumberToObject(json, "trim", out->trim_dB);
    cJSON_AddNumberToObject(json, "delay", out->delay_ms);
    cJSON_AddNumberToObject(json, "polarity", out->polarity);
    cJSON_AddBoolToObject(json, "pinkNoise", out->pinkNoise);

    /* Channel 名稱 */
    char name[16];
    if (out->channel < 8)
        snprintf(name, sizeof(name), "Output %d", out->channel + 1);
    else
        snprintf(name, sizeof(name), "PreOut %d", out->channel + 1);
    cJSON_AddStringToObject(json, "name", name);

    /* Limiter */
    cJSON* limiter = cJSON_CreateObject();
    if(limiter == NULL) return false;
    cJSON_AddBoolToObject(limiter, "enabled", out->limiter.enabled);
    cJSON_AddNumberToObject(limiter, "threshold", out->limiter.threshold_dB);
    cJSON_AddItemToObject(json, "limiter", limiter);

    /* HighPass */
    cJSON* hp = cJSON_CreateObject();
    if(hp == NULL) return false;
    cJSON_AddBoolToObject(hp, "enabled", out->highpass.enabled);
    cJSON_AddNumberToObject(hp, "freq", out->highpass.freq);
    cJSON_AddNumberToObject(hp, "order", out->highpass.order);
    cJSON_AddNumberToObject(hp, "shape", out->highpass.shape);
    cJSON_AddItemToObject(json, "highpass", hp);

    /* LowPass */
    cJSON* lp = cJSON_CreateObject();
    if(lp == NULL) return false;
    cJSON_AddBoolToObject(lp, "enabled", out->lowpass.enabled);
    cJSON_AddNumberToObject(lp, "freq", out->lowpass.freq);
    cJSON_AddNumberToObject(lp, "order", out->lowpass.order);
    cJSON_AddNumberToObject(lp, "shape", out->lowpass.shape);
    cJSON_AddItemToObject(json, "lowpass", lp);

    /* EQ Bands */
    cJSON* eq_arr = cJSON_CreateArray();
    if(eq_arr == NULL) return false;
    for (int i = 0; i < MAX_EQ_BANDS; i++)
    {
        cJSON* eq = cJSON_CreateObject();
        if(eq == NULL)
        {
             cJSON_Delete(eq_arr);
             return false;
        }
        cJSON_AddNumberToObject(eq, "band", i);
        cJSON_AddBoolToObject(eq, "enabled", out->eq[i].enabled);
        cJSON_AddNumberToObject(eq, "type", out->eq[i].type);
        cJSON_AddNumberToObject(eq, "freq", out->eq[i].freq);
        cJSON_AddNumberToObject(eq, "gain", out->eq[i].gain);
        cJSON_AddNumberToObject(eq, "q", out->eq[i].q);
        cJSON_AddItemToArray(eq_arr, eq);
    }
    cJSON_AddItemToObject(json, "eq", eq_arr);

    return true;
}

/**
 * @brief GET /DSP/Output - 取得所有 Output 狀態
 */
int DSP_Amplifier_CGI_Output_All(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_GET)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    UART_Printf("[DSP_APP] /DSP/Output GET all\n");

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json==NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    cJSON_AddNumberToObject(rsp_json, "count", MAX_OUTPUT_CHANNELS);

    cJSON* outputs_arr = cJSON_CreateArray();
    if(outputs_arr==NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    cJSON_AddItemToObject(rsp_json, "outputs", outputs_arr);

    for(uint8_t i = 0; i < MAX_OUTPUT_CHANNELS; i++)
    {
        const DSP_OutputStatus* out = DSP_Amplifier_Get_Output(i);
        if(out != NULL)
        {
            cJSON* out_json = cJSON_CreateObject();
            if(out_json != NULL)
            {
                if(!Output_ToJSON(out_json, out))
                {
                    cJSON_Delete(out_json);
                    cJSON_Delete(rsp_json);
                    return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
                }
                cJSON_AddItemToArray(outputs_arr, out_json);
            }
            else
            {
                cJSON_Delete(rsp_json);
                return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
        }
    }

    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

/**
 * @brief 解析 Output channel 和子路徑
 * @return channel number, or -1 if invalid
 */
static int ParseOutputPath(const char* url, const char** sub_path)
{
    const char *rest = NULL;
    if (HTTPd_CGI_PathStartsWith(url, "/DSP/Output/", &rest) < 0)
        return -1;

    int channel = HTTPd_CGI_ParseUint(rest);
    if (channel < 0 || channel >= MAX_OUTPUT_CHANNELS)
        return -1;

    /* 找子路徑 (例如 /DSP/Output/0/Trim 中的 /Trim) */
    if (sub_path)
    {
        const char* slash = rest;
        while (*slash && *slash != '/') slash++;
        *sub_path = (*slash == '/') ? slash : NULL;
    }
    return channel;
}

/**
 * @brief 處理 Output 單一參數設定
 */
int DSP_Amplifier_CGI_Output_Single(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData==NULL) return HTTPD_CGI_DONE;

    const char* req_url = HTTPd_Get_CGI_Request_URL(connData);
    const char* sub_path = NULL;
    int channel = ParseOutputPath(req_url, &sub_path);

    if (channel < 0)
        return HTTPD_CGI_NOTFOUND;

    const DSP_OutputStatus* current = DSP_Amplifier_Get_Output(channel);
    uint8_t mode = current->mode;

    /* GET: 取得 Output 狀態 */
    if(HTTPd_Get_CGI_Request_Type(connData) == HTTPd_Method_GET)
    {
        UART_Printf("[DSP_APP] /DSP/Output/%d GET\n", channel);
        cJSON* rsp_json = cJSON_CreateObject();
        if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        if(!Output_ToJSON(rsp_json, current))
        {
            cJSON_Delete(rsp_json);
            return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
        }
        return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
    }

    /* POST: 設定參數 */
    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_POST)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", NULL, 0);
    }

    const uint8_t* req_data = HTTPd_Get_CGI_Request_Data(connData);
    if(req_data == NULL)
        return HTTPd_Send_CGI_Response(connData, 400, "txt", NULL, 0);

    UART_Printf("[DSP_APP] /DSP/Output/%d POST: %s\n", channel, req_data);

    cJSON* req_json = cJSON_Parse((const char*)req_data);
    if(req_json == NULL)
        return HTTPd_Send_CGI_Response(connData, 422, "txt", NULL, 0);

    /* 取得 mode (可選) */
    cJSON* c_mode = cJSON_GetObjectItem(req_json, "mode");
    if(c_mode && c_mode->type == cJSON_Number) mode = (uint8_t)c_mode->valueint;

    int result = 0;

    /* 根據子路徑處理不同參數 */
    if (sub_path == NULL)
    {
        /* 完整設定 - 逐個處理 */
        cJSON* c_trim = cJSON_GetObjectItem(req_json, "trim");
        if(c_trim && c_trim->type == cJSON_Number)
            DSP_Amplifier_Set_Output_Trim(channel, mode, c_trim->valuedouble);

        cJSON* c_delay = cJSON_GetObjectItem(req_json, "delay");
        if(c_delay && c_delay->type == cJSON_Number)
            DSP_Amplifier_Set_Output_Delay(channel, mode, (uint8_t)c_delay->valueint);

        cJSON* c_pol = cJSON_GetObjectItem(req_json, "polarity");
        if(c_pol && c_pol->type == cJSON_Number)
            DSP_Amplifier_Set_Output_Polarity(channel, mode, (uint8_t)c_pol->valueint);

        cJSON* c_pink = cJSON_GetObjectItem(req_json, "pinkNoise");
        if(c_pink)
            DSP_Amplifier_Set_Output_PinkNoise(channel, mode,
                (c_pink->type == cJSON_True) ? 1 : (c_pink->type == cJSON_Number ? c_pink->valueint : 0));
    }
    else if (strncmp(sub_path, "/Trim", 5) == 0)
    {
        cJSON* c_val = cJSON_GetObjectItem(req_json, "trim");
        if(c_val && c_val->type == cJSON_Number)
            result = DSP_Amplifier_Set_Output_Trim(channel, mode, c_val->valuedouble);
    }
    else if (strncmp(sub_path, "/Delay", 6) == 0)
    {
        cJSON* c_val = cJSON_GetObjectItem(req_json, "delay");
        if(c_val && c_val->type == cJSON_Number)
            result = DSP_Amplifier_Set_Output_Delay(channel, mode, (uint8_t)c_val->valueint);
    }
    else if (strncmp(sub_path, "/Polarity", 9) == 0)
    {
        cJSON* c_val = cJSON_GetObjectItem(req_json, "polarity");
        if(c_val && c_val->type == cJSON_Number)
            result = DSP_Amplifier_Set_Output_Polarity(channel, mode, (uint8_t)c_val->valueint);
    }
    else if (strncmp(sub_path, "/PinkNoise", 10) == 0)
    {
        cJSON* c_val = cJSON_GetObjectItem(req_json, "enabled");
        if(c_val)
            result = DSP_Amplifier_Set_Output_PinkNoise(channel, mode,
                (c_val->type == cJSON_True) ? 1 : (c_val->type == cJSON_Number ? c_val->valueint : 0));
    }
    else if (strncmp(sub_path, "/Enabled", 8) == 0)
    {
        cJSON* c_val = cJSON_GetObjectItem(req_json, "enabled");
        if(c_val)
            result = DSP_Amplifier_Set_Output_Enable(channel, mode,
                (c_val->type == cJSON_True) ? 1 : (c_val->type == cJSON_Number ? c_val->valueint : 0));
    }
    else if (strncmp(sub_path, "/Limiter", 8) == 0)
    {
        uint8_t en = current->limiter.enabled;
        double thresh = current->limiter.threshold_dB;
        cJSON* c_en = cJSON_GetObjectItem(req_json, "enabled");
        if(c_en) en = (c_en->type == cJSON_True) ? 1 : (c_en->type == cJSON_Number ? c_en->valueint : 0);
        cJSON* c_th = cJSON_GetObjectItem(req_json, "threshold");
        if(c_th && c_th->type == cJSON_Number) thresh = c_th->valuedouble;
        result = DSP_Amplifier_Set_Output_Limiter(channel, mode, en, thresh);
    }
    else if (strncmp(sub_path, "/HighPass", 9) == 0)
    {
        uint8_t en = current->highpass.enabled;
        double freq = current->highpass.freq;
        uint8_t order = current->highpass.order;
        uint8_t shape = current->highpass.shape;
        cJSON* c_en = cJSON_GetObjectItem(req_json, "enabled");
        if(c_en) en = (c_en->type == cJSON_True) ? 1 : (c_en->type == cJSON_Number ? c_en->valueint : 0);
        cJSON* c_freq = cJSON_GetObjectItem(req_json, "freq");
        if(c_freq && c_freq->type == cJSON_Number) freq = c_freq->valuedouble;
        cJSON* c_ord = cJSON_GetObjectItem(req_json, "order");
        if(c_ord && c_ord->type == cJSON_Number) order = (uint8_t)c_ord->valueint;
        cJSON* c_shp = cJSON_GetObjectItem(req_json, "shape");
        if(c_shp && c_shp->type == cJSON_Number) shape = (uint8_t)c_shp->valueint;
        result = DSP_Amplifier_Set_Output_HighPass(channel, mode, en, freq, order, shape);
    }
    else if (strncmp(sub_path, "/LowPass", 8) == 0)
    {
        uint8_t en = current->lowpass.enabled;
        double freq = current->lowpass.freq;
        uint8_t order = current->lowpass.order;
        uint8_t shape = current->lowpass.shape;
        cJSON* c_en = cJSON_GetObjectItem(req_json, "enabled");
        if(c_en) en = (c_en->type == cJSON_True) ? 1 : (c_en->type == cJSON_Number ? c_en->valueint : 0);
        cJSON* c_freq = cJSON_GetObjectItem(req_json, "freq");
        if(c_freq && c_freq->type == cJSON_Number) freq = c_freq->valuedouble;
        cJSON* c_ord = cJSON_GetObjectItem(req_json, "order");
        if(c_ord && c_ord->type == cJSON_Number) order = (uint8_t)c_ord->valueint;
        cJSON* c_shp = cJSON_GetObjectItem(req_json, "shape");
        if(c_shp && c_shp->type == cJSON_Number) shape = (uint8_t)c_shp->valueint;
        result = DSP_Amplifier_Set_Output_LowPass(channel, mode, en, freq, order, shape);
    }
    else if (strncmp(sub_path, "/EQ/", 4) == 0)
    {
        int eq_idx = HTTPd_CGI_ParseUint(sub_path + 4);
        if (eq_idx < 0 || eq_idx >= MAX_EQ_BANDS)
        {
            cJSON_Delete(req_json);
            return HTTPD_CGI_NOTFOUND;
        }
        uint8_t en = current->eq[eq_idx].enabled;
        uint8_t type = current->eq[eq_idx].type;
        double freq = current->eq[eq_idx].freq;
        double gain = current->eq[eq_idx].gain;
        double q = current->eq[eq_idx].q;
        cJSON* c_en = cJSON_GetObjectItem(req_json, "enabled");
        if(c_en) en = (c_en->type == cJSON_True) ? 1 : (c_en->type == cJSON_Number ? c_en->valueint : 0);
        cJSON* c_type = cJSON_GetObjectItem(req_json, "type");
        if(c_type && c_type->type == cJSON_Number) type = (uint8_t)c_type->valueint;
        cJSON* c_freq = cJSON_GetObjectItem(req_json, "freq");
        if(c_freq && c_freq->type == cJSON_Number) freq = c_freq->valuedouble;
        cJSON* c_gain = cJSON_GetObjectItem(req_json, "gain");
        if(c_gain && c_gain->type == cJSON_Number) gain = c_gain->valuedouble;
        cJSON* c_q = cJSON_GetObjectItem(req_json, "q");
        if(c_q && c_q->type == cJSON_Number) q = c_q->valuedouble;
        result = DSP_Amplifier_Set_Output_EQ(channel, mode, eq_idx, en, type, freq, gain, q);
    }

    cJSON_Delete(req_json);

    /* 回應更新後的狀態 */
    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    const DSP_OutputStatus* updated = DSP_Amplifier_Get_Output(channel);
    if(!Output_ToJSON(rsp_json, updated))
    {
         cJSON_Delete(rsp_json);
         return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    cJSON_AddNumberToObject(rsp_json, "result", result);

    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

//---------------------------------------------------------------------------------------------------------
// Settings 設定持久化端點
//---------------------------------------------------------------------------------------------------------

/**
 * @brief Settings Save CGI Handler
 * POST /DSP/Settings/Save - 儲存目前設定到 Flash
 */
int DSP_Amplifier_CGI_Settings_Save(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData == NULL) return HTTPD_CGI_DONE;

    UART_Printf("[DSP_APP] /DSP/Settings/Save request received, method=%d\n", HTTPd_Get_CGI_Request_Type(connData));

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_POST)
    {
        UART_Printf("[DSP_APP] /DSP/Settings/Save rejected: not POST\n");
        return HTTPd_Send_CGI_Response(connData, 405, "txt", (uint8_t*)"Method Not Allowed", 18);
    }

    UART_Printf("[DSP_APP] /DSP/Settings/Save calling DSP_Settings_Save()...\n");
    int result = DSP_Settings_Save();
    UART_Printf("[DSP_APP] /DSP/Settings/Save result=%d\n", result);

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    if(result == 0)
    {
        cJSON_AddStringToObject(rsp_json, "status", "ok");
        cJSON_AddStringToObject(rsp_json, "message", "Settings saved to Flash");
    }
    else
    {
        cJSON_AddStringToObject(rsp_json, "status", "error");
        cJSON_AddStringToObject(rsp_json, "message", "Failed to save settings");
    }
    cJSON_AddNumberToObject(rsp_json, "result", result);

    return HTTPd_Send_CGI_JSON_Response(connData, result == 0 ? 200 : 500, rsp_json, true);
}

/**
 * @brief Settings Reset CGI Handler
 * POST /DSP/Settings/Reset - 重設為預設值並儲存到 Flash
 */
int DSP_Amplifier_CGI_Settings_Reset(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData == NULL) return HTTPD_CGI_DONE;

    UART_Printf("[DSP_APP] /DSP/Settings/Reset request received, method=%d\n", HTTPd_Get_CGI_Request_Type(connData));

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_POST)
    {
        UART_Printf("[DSP_APP] /DSP/Settings/Reset rejected: not POST\n");
        return HTTPd_Send_CGI_Response(connData, 405, "txt", (uint8_t*)"Method Not Allowed", 18);
    }

    UART_Printf("[DSP_APP] /DSP/Settings/Reset calling DSP_Settings_Reset()...\n");
    int result = DSP_Settings_Reset();
    UART_Printf("[DSP_APP] /DSP/Settings/Reset result=%d\n", result);

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    if(result == 0)
    {
        cJSON_AddStringToObject(rsp_json, "status", "ok");
        cJSON_AddStringToObject(rsp_json, "message", "Settings reset to defaults");
    }
    else
    {
        cJSON_AddStringToObject(rsp_json, "status", "error");
        cJSON_AddStringToObject(rsp_json, "message", "Failed to reset settings");
    }
    cJSON_AddNumberToObject(rsp_json, "result", result);

    return HTTPd_Send_CGI_JSON_Response(connData, result == 0 ? 200 : 500, rsp_json, true);
}

/**
 * @brief State CGI Handler
 * GET /DSP/State - 取得完整系統狀態 (Internal UI State)
 */
int DSP_Amplifier_CGI_State(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData == NULL) return HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_GET)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", (uint8_t*)"Method Not Allowed", 18);
    }

    UART_Printf("[DSP_APP] /DSP/State GET request\n");

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    /* System 狀態 */
    cJSON* system_json = cJSON_CreateObject();
    cJSON_AddBoolToObject(system_json, "power", DSP_Amplifier_Get_Power() == DSP_POWER_ON);
    cJSON_AddStringToObject(system_json, "firmwareVersion", "1.0.0");
    cJSON_AddItemToObject(rsp_json, "system", system_json);

    /* Inputs 簡化陣列 - 只顯示基本資訊 */
    cJSON* inputs_arr = cJSON_CreateArray();
    if(inputs_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    for(uint8_t i = 0; i < MAX_INPUT_CHANNELS; i++)
    {
        const DSP_InputChannelStatus* ch = DSP_Amplifier_Get_Input(i);
        if(ch != NULL)
        {
            cJSON* ch_json = cJSON_CreateObject();
            if(ch_json == NULL)
            {
                 cJSON_Delete(rsp_json);
                 return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            cJSON_AddNumberToObject(ch_json, "ch", ch->channel);
            cJSON_AddNumberToObject(ch_json, "trim", ch->trim_dB);
            cJSON_AddBoolToObject(ch_json, "en", ch->enabled);
            cJSON_AddItemToArray(inputs_arr, ch_json);
        }
    }
    cJSON_AddItemToObject(rsp_json, "inputs", inputs_arr);

    /* Zones 簡化陣列 */
    cJSON* zones_arr = cJSON_CreateArray();
    if(zones_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    for(uint8_t i = 0; i < MAX_ZONES; i++)
    {
        const DSP_ZoneStatus* z = DSP_Amplifier_Get_Zone(i);
        if(z != NULL)
        {
            cJSON* z_json = cJSON_CreateObject();
            if(z_json == NULL)
            {
                 cJSON_Delete(rsp_json);
                 return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            cJSON_AddNumberToObject(z_json, "z", z->zone);
            cJSON_AddNumberToObject(z_json, "vol", z->volume);
            cJSON_AddBoolToObject(z_json, "en", z->enabled);
            cJSON_AddItemToArray(zones_arr, z_json);
        }
    }
    cJSON_AddItemToObject(rsp_json, "zones", zones_arr);

    /* Outputs 簡化陣列 - 只顯示基本資訊，不含 EQ */
    cJSON* outputs_arr = cJSON_CreateArray();
    if(outputs_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    for(uint8_t i = 0; i < MAX_OUTPUT_CHANNELS; i++)
    {
        const DSP_OutputStatus* out = DSP_Amplifier_Get_Output(i);
        if(out != NULL)
        {
            cJSON* out_json = cJSON_CreateObject();
            if(out_json == NULL)
            {
                 cJSON_Delete(rsp_json);
                 return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            cJSON_AddNumberToObject(out_json, "ch", out->channel);
            cJSON_AddNumberToObject(out_json, "trim", out->trim_dB);
            cJSON_AddNumberToObject(out_json, "delay", out->delay_ms);
            cJSON_AddBoolToObject(out_json, "en", out->enabled);
            cJSON_AddItemToArray(outputs_arr, out_json);
        }
    }
    cJSON_AddItemToObject(rsp_json, "outputs", outputs_arr);

    UART_Printf("[DSP_APP] /DSP/State sending response\n");
    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

/**
 * @brief Registers CGI Handler
 * GET /DSP/Registers - 取得 DSP 暫存器地址表 (關鍵暫存器)
 */
int DSP_Amplifier_CGI_Registers(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData == NULL) return HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_GET)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", (uint8_t*)"Method Not Allowed", 18);
    }

    UART_Printf("[DSP_APP] /DSP/Registers GET request\n");

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    cJSON* regs_arr = cJSON_CreateArray();
    if(regs_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }

    /* SafeLoad 暫存器 */
    cJSON* reg;
    reg = cJSON_CreateObject();
    if (reg) {
        cJSON_AddStringToObject(reg, "name", "SafeLoad_Data0");
        cJSON_AddNumberToObject(reg, "address", 24576);
        cJSON_AddStringToObject(reg, "type", "data");
        cJSON_AddItemToArray(regs_arr, reg);
    }

    reg = cJSON_CreateObject();
    if (reg) {
        cJSON_AddStringToObject(reg, "name", "SafeLoad_Address");
        cJSON_AddNumberToObject(reg, "address", 24581);
        cJSON_AddStringToObject(reg, "type", "control");
        cJSON_AddItemToArray(regs_arr, reg);
    }

    reg = cJSON_CreateObject();
    if (reg) {
        cJSON_AddStringToObject(reg, "name", "SafeLoad_NumLower");
        cJSON_AddNumberToObject(reg, "address", 24582);
        cJSON_AddStringToObject(reg, "type", "control");
        cJSON_AddItemToArray(regs_arr, reg);
    }

    /* Zone Volume 暫存器 */
    const uint16_t zone_vol_addrs[] = {383, 380, 377, 374, 371, 368, 365, 362};
    for(int i = 0; i < 8; i++)
    {
        reg = cJSON_CreateObject();
        if (reg) {
            char name[32];
            snprintf(name, sizeof(name), "Zone%d_Volume", i + 1);
            cJSON_AddStringToObject(reg, "name", name);
            cJSON_AddNumberToObject(reg, "address", zone_vol_addrs[i]);
            cJSON_AddStringToObject(reg, "type", "8.24");
            cJSON_AddItemToArray(regs_arr, reg);
        }
    }

    /* Output Delay 暫存器 */
    const uint16_t out_delay_addrs[] = {1037, 1036, 1035, 1034, 1033, 1032, 1031, 1028, 1030, 1029};
    for(int i = 0; i < 10; i++)
    {
        reg = cJSON_CreateObject();
        if (reg) {
            char name[32];
            snprintf(name, sizeof(name), "Output%d_Delay", i + 1);
            cJSON_AddStringToObject(reg, "name", name);
            cJSON_AddNumberToObject(reg, "address", out_delay_addrs[i]);
            cJSON_AddStringToObject(reg, "type", "integer");
            cJSON_AddItemToArray(regs_arr, reg);
        }
    }

    /* Output Polarity (Invert) 暫存器 */
    const uint16_t out_invert_addrs[] = {1419, 1418, 1417, 1416, 1415, 1414, 1413, 1410, 1412, 1411};
    for(int i = 0; i < 10; i++)
    {
        reg = cJSON_CreateObject();
        if (reg) {
            char name[32];
            snprintf(name, sizeof(name), "Output%d_Polarity", i + 1);
            cJSON_AddStringToObject(reg, "name", name);
            cJSON_AddNumberToObject(reg, "address", out_invert_addrs[i]);
            cJSON_AddStringToObject(reg, "type", "integer");
            cJSON_AddItemToArray(regs_arr, reg);
        }
    }

    cJSON_AddNumberToObject(rsp_json, "count", cJSON_GetArraySize(regs_arr));
    cJSON_AddItemToObject(rsp_json, "registers", regs_arr);

    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

/**
 * @brief Parameters CGI Handler
 * GET /DSP/Parameters - 取得當前 DSP 參數值 (簡化視圖)
 */
int DSP_Amplifier_CGI_Parameters(HTTPd_WebSocked_Client_Connection *connData)
{
    if(connData == NULL) return HTTPD_CGI_DONE;

    if(HTTPd_Get_CGI_Request_Type(connData) != HTTPd_Method_GET)
    {
        return HTTPd_Send_CGI_Response(connData, 405, "txt", (uint8_t*)"Method Not Allowed", 18);
    }

    UART_Printf("[DSP_APP] /DSP/Parameters GET request\n");

    cJSON* rsp_json = cJSON_CreateObject();
    if(rsp_json == NULL) return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);

    /* Inputs 參數 */
    cJSON* inputs_arr = cJSON_CreateArray();
    if(inputs_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    for(uint8_t i = 0; i < MAX_INPUT_CHANNELS; i++)
    {
        const DSP_InputChannelStatus* ch = DSP_Amplifier_Get_Input(i);
        if(ch != NULL)
        {
            cJSON* ch_json = cJSON_CreateObject();
            if(ch_json == NULL)
            {
                 cJSON_Delete(rsp_json);
                 return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            cJSON_AddNumberToObject(ch_json, "channel", ch->channel);
            cJSON_AddNumberToObject(ch_json, "trim", ch->trim_dB);
            cJSON_AddBoolToObject(ch_json, "enabled", ch->enabled);
            cJSON_AddItemToArray(inputs_arr, ch_json);
        }
    }
    cJSON_AddItemToObject(rsp_json, "inputs", inputs_arr);

    /* Zones 參數 */
    cJSON* zones_arr = cJSON_CreateArray();
    if(zones_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    for(uint8_t i = 0; i < MAX_ZONES; i++)
    {
        const DSP_ZoneStatus* z = DSP_Amplifier_Get_Zone(i);
        if(z != NULL)
        {
            cJSON* z_json = cJSON_CreateObject();
            if(z_json == NULL)
            {
                 cJSON_Delete(rsp_json);
                 return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            cJSON_AddNumberToObject(z_json, "zone", z->zone);
            cJSON_AddNumberToObject(z_json, "volume", z->volume);
            cJSON_AddBoolToObject(z_json, "enabled", z->enabled);
            cJSON_AddNumberToObject(z_json, "inputSels", z->inputSels);
            cJSON_AddNumberToObject(z_json, "outputSels", z->outputSels);
            cJSON_AddItemToArray(zones_arr, z_json);
        }
    }
    cJSON_AddItemToObject(rsp_json, "zones", zones_arr);

    /* Outputs 參數 */
    cJSON* outputs_arr = cJSON_CreateArray();
    if(outputs_arr == NULL)
    {
        cJSON_Delete(rsp_json);
        return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
    }
    for(uint8_t i = 0; i < MAX_OUTPUT_CHANNELS; i++)
    {
        const DSP_OutputStatus* out = DSP_Amplifier_Get_Output(i);
        if(out != NULL)
        {
            cJSON* out_json = cJSON_CreateObject();
            if(out_json == NULL)
            {
                 cJSON_Delete(rsp_json);
                 return HTTPd_Send_CGI_Response(connData, 500, "txt", NULL, 0);
            }
            cJSON_AddNumberToObject(out_json, "channel", out->channel);
            cJSON_AddNumberToObject(out_json, "trim", out->trim_dB);
            cJSON_AddNumberToObject(out_json, "delay", out->delay_ms);
            cJSON_AddNumberToObject(out_json, "polarity", out->polarity);
            cJSON_AddBoolToObject(out_json, "pinkNoise", out->pinkNoise);
            cJSON_AddBoolToObject(out_json, "enabled", out->enabled);

            /* Limiter */
            cJSON* limiter = cJSON_CreateObject();
            if(limiter != NULL)
            {
                 cJSON_AddBoolToObject(limiter, "enabled", out->limiter.enabled);
                 cJSON_AddNumberToObject(limiter, "threshold", out->limiter.threshold_dB);
                 cJSON_AddItemToObject(out_json, "limiter", limiter);
            }

            /* HighPass */
            cJSON* hp = cJSON_CreateObject();
            if(hp != NULL)
            {
                 cJSON_AddBoolToObject(hp, "enabled", out->highpass.enabled);
                 cJSON_AddNumberToObject(hp, "freq", out->highpass.freq);
                 cJSON_AddItemToObject(out_json, "highpass", hp);
            }

            /* LowPass */
            cJSON* lp = cJSON_CreateObject();
            if(lp != NULL)
            {
                 cJSON_AddBoolToObject(lp, "enabled", out->lowpass.enabled);
                 cJSON_AddNumberToObject(lp, "freq", out->lowpass.freq);
                 cJSON_AddItemToObject(out_json, "lowpass", lp);
            }

            cJSON_AddItemToArray(outputs_arr, out_json);
        }
    }
    cJSON_AddItemToObject(rsp_json, "outputs", outputs_arr);

    return HTTPd_Send_CGI_JSON_Response(connData, 200, rsp_json, true);
}

int Neon_APP_Device_Init()
{
        HTTPd_Register_CGI_URL_Callback("/DSP_Amplifier", DSP_Amplifier_CGI_Root, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP_Amplifier/Num", DSP_Amplifier_CGI_Amplifier_Num, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP_Amplifier/*", DSP_Amplifier_CGI_Amplifier_Any_Number, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP_Amplifier/Volume/*", DSP_Amplifier_CGI_Amplifier_Volume_Any_Number, NULL);

        /* Power 控制端點 */
        HTTPd_Register_CGI_URL_Callback("/DSP/Power", DSP_Amplifier_CGI_Power, NULL);

        /* Input 控制端點 */
        HTTPd_Register_CGI_URL_Callback("/DSP/Input", DSP_Amplifier_CGI_Input_All, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP/Input/*", DSP_Amplifier_CGI_Input_Channel, NULL);

        /* Zone 控制端點 */
        HTTPd_Register_CGI_URL_Callback("/DSP/Zone", DSP_Amplifier_CGI_Zone_All, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP/Zone/*", DSP_Amplifier_CGI_Zone_Single, NULL);

        /* Output 控制端點 */
        HTTPd_Register_CGI_URL_Callback("/DSP/Output", DSP_Amplifier_CGI_Output_All, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP/Output/*", DSP_Amplifier_CGI_Output_Single, NULL);

        /* Settings 設定持久化端點 */
        HTTPd_Register_CGI_URL_Callback("/DSP/Settings/Save", DSP_Amplifier_CGI_Settings_Save, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP/Settings/Reset", DSP_Amplifier_CGI_Settings_Reset, NULL);

        /* 系統狀態/除錯端點 */
        HTTPd_Register_CGI_URL_Callback("/DSP/State", DSP_Amplifier_CGI_State, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP/Registers", DSP_Amplifier_CGI_Registers, NULL);
        HTTPd_Register_CGI_URL_Callback("/DSP/Parameters", DSP_Amplifier_CGI_Parameters, NULL);

        DSP_Amplifier_Init();

        UART_Printf("[DSP_APP] Device Init Complete\n");
        UART_Printf("[DSP_APP] APIs: /DSP/Power, /DSP/Input, /DSP/Zone, /DSP/Output, /DSP/Settings, /DSP/State, /DSP/Registers, /DSP/Parameters\n");

        /* 啟動 UART 測試任務 - 已停用 */
        // DSP_UART_Test_Start();

        return 0;
}
