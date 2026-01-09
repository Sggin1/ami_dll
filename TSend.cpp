#include "Plugin.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

struct SiteInterface gSite;
static bool wsaInitialized = false;

static bool SendTCPSignal(int port, const char* message) {
    if (!wsaInitialized) {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            return false;
        }
        wsaInitialized = true;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        return false;
    }

    // Set timeout for faster failure
    DWORD timeout = 1000; // 1 second
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (char*)&timeout, sizeof(timeout));

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        closesocket(sock);
        return false;
    }

    int messageLen = strlen(message);
    int sent = send(sock, message, messageLen, 0);
    
    closesocket(sock);
    
    return (sent == messageLen);
}

static AmiVar TSend(int NumArgs, AmiVar* ArgsTable) {
    AmiVar result = gSite.AllocArrayResult();
    
    if (NumArgs < 1) {
        float* resultArray = result.array;
        int arraySize = gSite.GetArraySize();
        for (int i = 0; i < arraySize; i++) {
            resultArray[i] = -1.0f;
        }
        return result;
    }

    const char* payload = (ArgsTable[0].type == VAR_STRING && ArgsTable[0].string) ? ArgsTable[0].string : "";
    
    AmiVar chartIdResult = gSite.CallFunction("GetChartID", 0, NULL);
    int chartId = (int)chartIdResult.val;
    
    SYSTEMTIME st;
    GetLocalTime(&st);
    char timeStr[15];
    sprintf(timeStr, "%02d%02d%02d.%03d", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    
    // Simple pipe-delimited format instead of JSON
    char message[1024];
    sprintf(message, "%s|%d|%s\n", timeStr, chartId, payload);

    bool tcpSuccess = SendTCPSignal(5000, message);
    
    float* resultArray = result.array;
    int arraySize = gSite.GetArraySize();
    float resultValue = tcpSuccess ? 1.0f : 0.0f;
    
    for (int i = 0; i < arraySize; i++) {
        resultArray[i] = resultValue;
    }
    
    return result;
}

static AmiVar VTest(int NumArgs, AmiVar* ArgsTable) {
    AmiVar result = gSite.AllocArrayResult();
    
    float* resultArray = result.array;
    int arraySize = gSite.GetArraySize();
    
    for (int i = 0; i < arraySize; i++) {
        resultArray[i] = 42.0f;
    }
    
    return result;
}

FunctionTag gFunctionTable[] = {
    "VTest", { VTest, 0, 0, 0, 0, NULL },
    "TSend", { TSend, 0, 1, 0, 0, NULL }
};

int gFunctionTableSize = sizeof(gFunctionTable) / sizeof(FunctionTag);

PLUGINAPI int GetPluginInfo(struct PluginInfo* pInfo) {
    pInfo->nStructSize = sizeof(struct PluginInfo);
    pInfo->nType = PLUGIN_TYPE_AFL;
    pInfo->nVersion = 10000;
    pInfo->nIDCode = PIDCODE('T','S','N','D');
    strcpy(pInfo->szName, "TSend Plugin");
    strcpy(pInfo->szVendor, "Test");
    return TRUE;
}

PLUGINAPI int SetSiteInterface(struct SiteInterface* pSite) {
    gSite = *pSite;
    return TRUE;
}

PLUGINAPI int GetFunctionTable(FunctionTag** ppFunctionTable) {
    *ppFunctionTable = gFunctionTable;
    return gFunctionTableSize;
}

PLUGINAPI int Init() {
    return TRUE;
}

PLUGINAPI int Release() {
    if (wsaInitialized) {
        WSACleanup();
        wsaInitialized = false;
    }
    return TRUE;
}