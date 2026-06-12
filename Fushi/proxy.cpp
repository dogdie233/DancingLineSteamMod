#include "proxy.h"
#include <windows.h>

extern "C" FARPROC p_procs[47] = {0};

void SetupProxy() {
    TCHAR path[MAX_PATH];
    GetSystemDirectory(path, MAX_PATH);
    lstrcat(path, TEXT("\\hid.dll"));
    HMODULE hMod = LoadLibrary(path);
    if (!hMod) return;

    p_procs[0] = GetProcAddress(hMod, "HidD_FlushQueue");
    p_procs[1] = GetProcAddress(hMod, "HidD_FreePreparsedData");
    p_procs[2] = GetProcAddress(hMod, "HidD_GetAttributes");
    p_procs[3] = GetProcAddress(hMod, "HidD_GetConfiguration");
    p_procs[4] = GetProcAddress(hMod, "HidD_GetFeature");
    p_procs[5] = GetProcAddress(hMod, "HidD_GetHidGuid");
    p_procs[6] = GetProcAddress(hMod, "HidD_GetIndexedString");
    p_procs[7] = GetProcAddress(hMod, "HidD_GetInputReport");
    p_procs[8] = GetProcAddress(hMod, "HidD_GetManufacturerString");
    p_procs[9] = GetProcAddress(hMod, "HidD_GetMsGenreDescriptor");
    p_procs[10] = GetProcAddress(hMod, "HidD_GetNumInputBuffers");
    p_procs[11] = GetProcAddress(hMod, "HidD_GetPhysicalDescriptor");
    p_procs[12] = GetProcAddress(hMod, "HidD_GetPreparsedData");
    p_procs[13] = GetProcAddress(hMod, "HidD_GetProductString");
    p_procs[14] = GetProcAddress(hMod, "HidD_GetSerialNumberString");
    p_procs[15] = GetProcAddress(hMod, "HidD_Hello");
    p_procs[16] = GetProcAddress(hMod, "HidD_SetConfiguration");
    p_procs[17] = GetProcAddress(hMod, "HidD_SetFeature");
    p_procs[18] = GetProcAddress(hMod, "HidD_SetNumInputBuffers");
    p_procs[19] = GetProcAddress(hMod, "HidD_SetOutputReport");
    p_procs[20] = GetProcAddress(hMod, "HidP_GetButtonArray");
    p_procs[21] = GetProcAddress(hMod, "HidP_GetButtonCaps");
    p_procs[22] = GetProcAddress(hMod, "HidP_GetCaps");
    p_procs[23] = GetProcAddress(hMod, "HidP_GetData");
    p_procs[24] = GetProcAddress(hMod, "HidP_GetExtendedAttributes");
    p_procs[25] = GetProcAddress(hMod, "HidP_GetLinkCollectionNodes");
    p_procs[26] = GetProcAddress(hMod, "HidP_GetScaledUsageValue");
    p_procs[27] = GetProcAddress(hMod, "HidP_GetSpecificButtonCaps");
    p_procs[28] = GetProcAddress(hMod, "HidP_GetSpecificValueCaps");
    p_procs[29] = GetProcAddress(hMod, "HidP_GetUsageValue");
    p_procs[30] = GetProcAddress(hMod, "HidP_GetUsageValueArray");
    p_procs[31] = GetProcAddress(hMod, "HidP_GetUsages");
    p_procs[32] = GetProcAddress(hMod, "HidP_GetUsagesEx");
    p_procs[33] = GetProcAddress(hMod, "HidP_GetValueCaps");
    p_procs[34] = GetProcAddress(hMod, "HidP_GetVersionInternal");
    p_procs[35] = GetProcAddress(hMod, "HidP_InitializeReportForID");
    p_procs[36] = GetProcAddress(hMod, "HidP_MaxDataListLength");
    p_procs[37] = GetProcAddress(hMod, "HidP_MaxUsageListLength");
    p_procs[38] = GetProcAddress(hMod, "HidP_SetButtonArray");
    p_procs[39] = GetProcAddress(hMod, "HidP_SetData");
    p_procs[40] = GetProcAddress(hMod, "HidP_SetScaledUsageValue");
    p_procs[41] = GetProcAddress(hMod, "HidP_SetUsageValue");
    p_procs[42] = GetProcAddress(hMod, "HidP_SetUsageValueArray");
    p_procs[43] = GetProcAddress(hMod, "HidP_SetUsages");
    p_procs[44] = GetProcAddress(hMod, "HidP_TranslateUsagesToI8042ScanCodes");
    p_procs[45] = GetProcAddress(hMod, "HidP_UnsetUsages");
    p_procs[46] = GetProcAddress(hMod, "HidP_UsageListDifference");
}

#ifndef _WIN64
extern "C" __declspec(naked) void HidD_FlushQueue_wrapper() { __asm { jmp dword ptr [p_procs + 0] } }
#pragma comment(linker, "/export:HidD_FlushQueue=HidD_FlushQueue_wrapper,@1")
extern "C" __declspec(naked) void HidD_FreePreparsedData_wrapper() { __asm { jmp dword ptr [p_procs + 4] } }
#pragma comment(linker, "/export:HidD_FreePreparsedData=HidD_FreePreparsedData_wrapper,@2")
extern "C" __declspec(naked) void HidD_GetAttributes_wrapper() { __asm { jmp dword ptr [p_procs + 8] } }
#pragma comment(linker, "/export:HidD_GetAttributes=HidD_GetAttributes_wrapper,@3")
extern "C" __declspec(naked) void HidD_GetConfiguration_wrapper() { __asm { jmp dword ptr [p_procs + 12] } }
#pragma comment(linker, "/export:HidD_GetConfiguration=HidD_GetConfiguration_wrapper,@4")
extern "C" __declspec(naked) void HidD_GetFeature_wrapper() { __asm { jmp dword ptr [p_procs + 16] } }
#pragma comment(linker, "/export:HidD_GetFeature=HidD_GetFeature_wrapper,@5")
extern "C" __declspec(naked) void HidD_GetHidGuid_wrapper() { __asm { jmp dword ptr [p_procs + 20] } }
#pragma comment(linker, "/export:HidD_GetHidGuid=HidD_GetHidGuid_wrapper,@6")
extern "C" __declspec(naked) void HidD_GetIndexedString_wrapper() { __asm { jmp dword ptr [p_procs + 24] } }
#pragma comment(linker, "/export:HidD_GetIndexedString=HidD_GetIndexedString_wrapper,@7")
extern "C" __declspec(naked) void HidD_GetInputReport_wrapper() { __asm { jmp dword ptr [p_procs + 28] } }
#pragma comment(linker, "/export:HidD_GetInputReport=HidD_GetInputReport_wrapper,@8")
extern "C" __declspec(naked) void HidD_GetManufacturerString_wrapper() { __asm { jmp dword ptr [p_procs + 32] } }
#pragma comment(linker, "/export:HidD_GetManufacturerString=HidD_GetManufacturerString_wrapper,@9")
extern "C" __declspec(naked) void HidD_GetMsGenreDescriptor_wrapper() { __asm { jmp dword ptr [p_procs + 36] } }
#pragma comment(linker, "/export:HidD_GetMsGenreDescriptor=HidD_GetMsGenreDescriptor_wrapper,@10")
extern "C" __declspec(naked) void HidD_GetNumInputBuffers_wrapper() { __asm { jmp dword ptr [p_procs + 40] } }
#pragma comment(linker, "/export:HidD_GetNumInputBuffers=HidD_GetNumInputBuffers_wrapper,@11")
extern "C" __declspec(naked) void HidD_GetPhysicalDescriptor_wrapper() { __asm { jmp dword ptr [p_procs + 44] } }
#pragma comment(linker, "/export:HidD_GetPhysicalDescriptor=HidD_GetPhysicalDescriptor_wrapper,@12")
extern "C" __declspec(naked) void HidD_GetPreparsedData_wrapper() { __asm { jmp dword ptr [p_procs + 48] } }
#pragma comment(linker, "/export:HidD_GetPreparsedData=HidD_GetPreparsedData_wrapper,@13")
extern "C" __declspec(naked) void HidD_GetProductString_wrapper() { __asm { jmp dword ptr [p_procs + 52] } }
#pragma comment(linker, "/export:HidD_GetProductString=HidD_GetProductString_wrapper,@14")
extern "C" __declspec(naked) void HidD_GetSerialNumberString_wrapper() { __asm { jmp dword ptr [p_procs + 56] } }
#pragma comment(linker, "/export:HidD_GetSerialNumberString=HidD_GetSerialNumberString_wrapper,@15")
extern "C" __declspec(naked) void HidD_Hello_wrapper() { __asm { jmp dword ptr [p_procs + 60] } }
#pragma comment(linker, "/export:HidD_Hello=HidD_Hello_wrapper,@16")
extern "C" __declspec(naked) void HidD_SetConfiguration_wrapper() { __asm { jmp dword ptr [p_procs + 64] } }
#pragma comment(linker, "/export:HidD_SetConfiguration=HidD_SetConfiguration_wrapper,@17")
extern "C" __declspec(naked) void HidD_SetFeature_wrapper() { __asm { jmp dword ptr [p_procs + 68] } }
#pragma comment(linker, "/export:HidD_SetFeature=HidD_SetFeature_wrapper,@18")
extern "C" __declspec(naked) void HidD_SetNumInputBuffers_wrapper() { __asm { jmp dword ptr [p_procs + 72] } }
#pragma comment(linker, "/export:HidD_SetNumInputBuffers=HidD_SetNumInputBuffers_wrapper,@19")
extern "C" __declspec(naked) void HidD_SetOutputReport_wrapper() { __asm { jmp dword ptr [p_procs + 76] } }
#pragma comment(linker, "/export:HidD_SetOutputReport=HidD_SetOutputReport_wrapper,@20")
extern "C" __declspec(naked) void HidP_GetButtonArray_wrapper() { __asm { jmp dword ptr [p_procs + 80] } }
#pragma comment(linker, "/export:HidP_GetButtonArray=HidP_GetButtonArray_wrapper,@21")
extern "C" __declspec(naked) void HidP_GetButtonCaps_wrapper() { __asm { jmp dword ptr [p_procs + 84] } }
#pragma comment(linker, "/export:HidP_GetButtonCaps=HidP_GetButtonCaps_wrapper,@22")
extern "C" __declspec(naked) void HidP_GetCaps_wrapper() { __asm { jmp dword ptr [p_procs + 88] } }
#pragma comment(linker, "/export:HidP_GetCaps=HidP_GetCaps_wrapper,@23")
extern "C" __declspec(naked) void HidP_GetData_wrapper() { __asm { jmp dword ptr [p_procs + 92] } }
#pragma comment(linker, "/export:HidP_GetData=HidP_GetData_wrapper,@24")
extern "C" __declspec(naked) void HidP_GetExtendedAttributes_wrapper() { __asm { jmp dword ptr [p_procs + 96] } }
#pragma comment(linker, "/export:HidP_GetExtendedAttributes=HidP_GetExtendedAttributes_wrapper,@25")
extern "C" __declspec(naked) void HidP_GetLinkCollectionNodes_wrapper() { __asm { jmp dword ptr [p_procs + 100] } }
#pragma comment(linker, "/export:HidP_GetLinkCollectionNodes=HidP_GetLinkCollectionNodes_wrapper,@26")
extern "C" __declspec(naked) void HidP_GetScaledUsageValue_wrapper() { __asm { jmp dword ptr [p_procs + 104] } }
#pragma comment(linker, "/export:HidP_GetScaledUsageValue=HidP_GetScaledUsageValue_wrapper,@27")
extern "C" __declspec(naked) void HidP_GetSpecificButtonCaps_wrapper() { __asm { jmp dword ptr [p_procs + 108] } }
#pragma comment(linker, "/export:HidP_GetSpecificButtonCaps=HidP_GetSpecificButtonCaps_wrapper,@28")
extern "C" __declspec(naked) void HidP_GetSpecificValueCaps_wrapper() { __asm { jmp dword ptr [p_procs + 112] } }
#pragma comment(linker, "/export:HidP_GetSpecificValueCaps=HidP_GetSpecificValueCaps_wrapper,@29")
extern "C" __declspec(naked) void HidP_GetUsageValue_wrapper() { __asm { jmp dword ptr [p_procs + 116] } }
#pragma comment(linker, "/export:HidP_GetUsageValue=HidP_GetUsageValue_wrapper,@30")
extern "C" __declspec(naked) void HidP_GetUsageValueArray_wrapper() { __asm { jmp dword ptr [p_procs + 120] } }
#pragma comment(linker, "/export:HidP_GetUsageValueArray=HidP_GetUsageValueArray_wrapper,@31")
extern "C" __declspec(naked) void HidP_GetUsages_wrapper() { __asm { jmp dword ptr [p_procs + 124] } }
#pragma comment(linker, "/export:HidP_GetUsages=HidP_GetUsages_wrapper,@32")
extern "C" __declspec(naked) void HidP_GetUsagesEx_wrapper() { __asm { jmp dword ptr [p_procs + 128] } }
#pragma comment(linker, "/export:HidP_GetUsagesEx=HidP_GetUsagesEx_wrapper,@33")
extern "C" __declspec(naked) void HidP_GetValueCaps_wrapper() { __asm { jmp dword ptr [p_procs + 132] } }
#pragma comment(linker, "/export:HidP_GetValueCaps=HidP_GetValueCaps_wrapper,@34")
extern "C" __declspec(naked) void HidP_GetVersionInternal_wrapper() { __asm { jmp dword ptr [p_procs + 136] } }
#pragma comment(linker, "/export:HidP_GetVersionInternal=HidP_GetVersionInternal_wrapper,@35")
extern "C" __declspec(naked) void HidP_InitializeReportForID_wrapper() { __asm { jmp dword ptr [p_procs + 140] } }
#pragma comment(linker, "/export:HidP_InitializeReportForID=HidP_InitializeReportForID_wrapper,@36")
extern "C" __declspec(naked) void HidP_MaxDataListLength_wrapper() { __asm { jmp dword ptr [p_procs + 144] } }
#pragma comment(linker, "/export:HidP_MaxDataListLength=HidP_MaxDataListLength_wrapper,@37")
extern "C" __declspec(naked) void HidP_MaxUsageListLength_wrapper() { __asm { jmp dword ptr [p_procs + 148] } }
#pragma comment(linker, "/export:HidP_MaxUsageListLength=HidP_MaxUsageListLength_wrapper,@38")
extern "C" __declspec(naked) void HidP_SetButtonArray_wrapper() { __asm { jmp dword ptr [p_procs + 152] } }
#pragma comment(linker, "/export:HidP_SetButtonArray=HidP_SetButtonArray_wrapper,@39")
extern "C" __declspec(naked) void HidP_SetData_wrapper() { __asm { jmp dword ptr [p_procs + 156] } }
#pragma comment(linker, "/export:HidP_SetData=HidP_SetData_wrapper,@40")
extern "C" __declspec(naked) void HidP_SetScaledUsageValue_wrapper() { __asm { jmp dword ptr [p_procs + 160] } }
#pragma comment(linker, "/export:HidP_SetScaledUsageValue=HidP_SetScaledUsageValue_wrapper,@41")
extern "C" __declspec(naked) void HidP_SetUsageValue_wrapper() { __asm { jmp dword ptr [p_procs + 164] } }
#pragma comment(linker, "/export:HidP_SetUsageValue=HidP_SetUsageValue_wrapper,@42")
extern "C" __declspec(naked) void HidP_SetUsageValueArray_wrapper() { __asm { jmp dword ptr [p_procs + 168] } }
#pragma comment(linker, "/export:HidP_SetUsageValueArray=HidP_SetUsageValueArray_wrapper,@43")
extern "C" __declspec(naked) void HidP_SetUsages_wrapper() { __asm { jmp dword ptr [p_procs + 172] } }
#pragma comment(linker, "/export:HidP_SetUsages=HidP_SetUsages_wrapper,@44")
extern "C" __declspec(naked) void HidP_TranslateUsagesToI8042ScanCodes_wrapper() { __asm { jmp dword ptr [p_procs + 176] } }
#pragma comment(linker, "/export:HidP_TranslateUsagesToI8042ScanCodes=HidP_TranslateUsagesToI8042ScanCodes_wrapper,@45")
extern "C" __declspec(naked) void HidP_UnsetUsages_wrapper() { __asm { jmp dword ptr [p_procs + 180] } }
#pragma comment(linker, "/export:HidP_UnsetUsages=HidP_UnsetUsages_wrapper,@46")
extern "C" __declspec(naked) void HidP_UsageListDifference_wrapper() { __asm { jmp dword ptr [p_procs + 184] } }
#pragma comment(linker, "/export:HidP_UsageListDifference=HidP_UsageListDifference_wrapper,@47")
#else
extern "C" void HidD_FlushQueue_wrapper();
#pragma comment(linker, "/export:HidD_FlushQueue=HidD_FlushQueue_wrapper,@1")
extern "C" void HidD_FreePreparsedData_wrapper();
#pragma comment(linker, "/export:HidD_FreePreparsedData=HidD_FreePreparsedData_wrapper,@2")
extern "C" void HidD_GetAttributes_wrapper();
#pragma comment(linker, "/export:HidD_GetAttributes=HidD_GetAttributes_wrapper,@3")
extern "C" void HidD_GetConfiguration_wrapper();
#pragma comment(linker, "/export:HidD_GetConfiguration=HidD_GetConfiguration_wrapper,@4")
extern "C" void HidD_GetFeature_wrapper();
#pragma comment(linker, "/export:HidD_GetFeature=HidD_GetFeature_wrapper,@5")
extern "C" void HidD_GetHidGuid_wrapper();
#pragma comment(linker, "/export:HidD_GetHidGuid=HidD_GetHidGuid_wrapper,@6")
extern "C" void HidD_GetIndexedString_wrapper();
#pragma comment(linker, "/export:HidD_GetIndexedString=HidD_GetIndexedString_wrapper,@7")
extern "C" void HidD_GetInputReport_wrapper();
#pragma comment(linker, "/export:HidD_GetInputReport=HidD_GetInputReport_wrapper,@8")
extern "C" void HidD_GetManufacturerString_wrapper();
#pragma comment(linker, "/export:HidD_GetManufacturerString=HidD_GetManufacturerString_wrapper,@9")
extern "C" void HidD_GetMsGenreDescriptor_wrapper();
#pragma comment(linker, "/export:HidD_GetMsGenreDescriptor=HidD_GetMsGenreDescriptor_wrapper,@10")
extern "C" void HidD_GetNumInputBuffers_wrapper();
#pragma comment(linker, "/export:HidD_GetNumInputBuffers=HidD_GetNumInputBuffers_wrapper,@11")
extern "C" void HidD_GetPhysicalDescriptor_wrapper();
#pragma comment(linker, "/export:HidD_GetPhysicalDescriptor=HidD_GetPhysicalDescriptor_wrapper,@12")
extern "C" void HidD_GetPreparsedData_wrapper();
#pragma comment(linker, "/export:HidD_GetPreparsedData=HidD_GetPreparsedData_wrapper,@13")
extern "C" void HidD_GetProductString_wrapper();
#pragma comment(linker, "/export:HidD_GetProductString=HidD_GetProductString_wrapper,@14")
extern "C" void HidD_GetSerialNumberString_wrapper();
#pragma comment(linker, "/export:HidD_GetSerialNumberString=HidD_GetSerialNumberString_wrapper,@15")
extern "C" void HidD_Hello_wrapper();
#pragma comment(linker, "/export:HidD_Hello=HidD_Hello_wrapper,@16")
extern "C" void HidD_SetConfiguration_wrapper();
#pragma comment(linker, "/export:HidD_SetConfiguration=HidD_SetConfiguration_wrapper,@17")
extern "C" void HidD_SetFeature_wrapper();
#pragma comment(linker, "/export:HidD_SetFeature=HidD_SetFeature_wrapper,@18")
extern "C" void HidD_SetNumInputBuffers_wrapper();
#pragma comment(linker, "/export:HidD_SetNumInputBuffers=HidD_SetNumInputBuffers_wrapper,@19")
extern "C" void HidD_SetOutputReport_wrapper();
#pragma comment(linker, "/export:HidD_SetOutputReport=HidD_SetOutputReport_wrapper,@20")
extern "C" void HidP_GetButtonArray_wrapper();
#pragma comment(linker, "/export:HidP_GetButtonArray=HidP_GetButtonArray_wrapper,@21")
extern "C" void HidP_GetButtonCaps_wrapper();
#pragma comment(linker, "/export:HidP_GetButtonCaps=HidP_GetButtonCaps_wrapper,@22")
extern "C" void HidP_GetCaps_wrapper();
#pragma comment(linker, "/export:HidP_GetCaps=HidP_GetCaps_wrapper,@23")
extern "C" void HidP_GetData_wrapper();
#pragma comment(linker, "/export:HidP_GetData=HidP_GetData_wrapper,@24")
extern "C" void HidP_GetExtendedAttributes_wrapper();
#pragma comment(linker, "/export:HidP_GetExtendedAttributes=HidP_GetExtendedAttributes_wrapper,@25")
extern "C" void HidP_GetLinkCollectionNodes_wrapper();
#pragma comment(linker, "/export:HidP_GetLinkCollectionNodes=HidP_GetLinkCollectionNodes_wrapper,@26")
extern "C" void HidP_GetScaledUsageValue_wrapper();
#pragma comment(linker, "/export:HidP_GetScaledUsageValue=HidP_GetScaledUsageValue_wrapper,@27")
extern "C" void HidP_GetSpecificButtonCaps_wrapper();
#pragma comment(linker, "/export:HidP_GetSpecificButtonCaps=HidP_GetSpecificButtonCaps_wrapper,@28")
extern "C" void HidP_GetSpecificValueCaps_wrapper();
#pragma comment(linker, "/export:HidP_GetSpecificValueCaps=HidP_GetSpecificValueCaps_wrapper,@29")
extern "C" void HidP_GetUsageValue_wrapper();
#pragma comment(linker, "/export:HidP_GetUsageValue=HidP_GetUsageValue_wrapper,@30")
extern "C" void HidP_GetUsageValueArray_wrapper();
#pragma comment(linker, "/export:HidP_GetUsageValueArray=HidP_GetUsageValueArray_wrapper,@31")
extern "C" void HidP_GetUsages_wrapper();
#pragma comment(linker, "/export:HidP_GetUsages=HidP_GetUsages_wrapper,@32")
extern "C" void HidP_GetUsagesEx_wrapper();
#pragma comment(linker, "/export:HidP_GetUsagesEx=HidP_GetUsagesEx_wrapper,@33")
extern "C" void HidP_GetValueCaps_wrapper();
#pragma comment(linker, "/export:HidP_GetValueCaps=HidP_GetValueCaps_wrapper,@34")
extern "C" void HidP_GetVersionInternal_wrapper();
#pragma comment(linker, "/export:HidP_GetVersionInternal=HidP_GetVersionInternal_wrapper,@35")
extern "C" void HidP_InitializeReportForID_wrapper();
#pragma comment(linker, "/export:HidP_InitializeReportForID=HidP_InitializeReportForID_wrapper,@36")
extern "C" void HidP_MaxDataListLength_wrapper();
#pragma comment(linker, "/export:HidP_MaxDataListLength=HidP_MaxDataListLength_wrapper,@37")
extern "C" void HidP_MaxUsageListLength_wrapper();
#pragma comment(linker, "/export:HidP_MaxUsageListLength=HidP_MaxUsageListLength_wrapper,@38")
extern "C" void HidP_SetButtonArray_wrapper();
#pragma comment(linker, "/export:HidP_SetButtonArray=HidP_SetButtonArray_wrapper,@39")
extern "C" void HidP_SetData_wrapper();
#pragma comment(linker, "/export:HidP_SetData=HidP_SetData_wrapper,@40")
extern "C" void HidP_SetScaledUsageValue_wrapper();
#pragma comment(linker, "/export:HidP_SetScaledUsageValue=HidP_SetScaledUsageValue_wrapper,@41")
extern "C" void HidP_SetUsageValue_wrapper();
#pragma comment(linker, "/export:HidP_SetUsageValue=HidP_SetUsageValue_wrapper,@42")
extern "C" void HidP_SetUsageValueArray_wrapper();
#pragma comment(linker, "/export:HidP_SetUsageValueArray=HidP_SetUsageValueArray_wrapper,@43")
extern "C" void HidP_SetUsages_wrapper();
#pragma comment(linker, "/export:HidP_SetUsages=HidP_SetUsages_wrapper,@44")
extern "C" void HidP_TranslateUsagesToI8042ScanCodes_wrapper();
#pragma comment(linker, "/export:HidP_TranslateUsagesToI8042ScanCodes=HidP_TranslateUsagesToI8042ScanCodes_wrapper,@45")
extern "C" void HidP_UnsetUsages_wrapper();
#pragma comment(linker, "/export:HidP_UnsetUsages=HidP_UnsetUsages_wrapper,@46")
extern "C" void HidP_UsageListDifference_wrapper();
#pragma comment(linker, "/export:HidP_UsageListDifference=HidP_UsageListDifference_wrapper,@47")
#endif
