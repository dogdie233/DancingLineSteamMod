import os

funcs = [
    "HidD_FlushQueue", "HidD_FreePreparsedData", "HidD_GetAttributes", "HidD_GetConfiguration", "HidD_GetFeature",
    "HidD_GetHidGuid", "HidD_GetIndexedString", "HidD_GetInputReport", "HidD_GetManufacturerString", "HidD_GetMsGenreDescriptor",
    "HidD_GetNumInputBuffers", "HidD_GetPhysicalDescriptor", "HidD_GetPreparsedData", "HidD_GetProductString", "HidD_GetSerialNumberString",
    "HidD_Hello", "HidD_SetConfiguration", "HidD_SetFeature", "HidD_SetNumInputBuffers", "HidD_SetOutputReport",
    "HidP_GetButtonArray", "HidP_GetButtonCaps", "HidP_GetCaps", "HidP_GetData", "HidP_GetExtendedAttributes",
    "HidP_GetLinkCollectionNodes", "HidP_GetScaledUsageValue", "HidP_GetSpecificButtonCaps", "HidP_GetSpecificValueCaps", "HidP_GetUsageValue",
    "HidP_GetUsageValueArray", "HidP_GetUsages", "HidP_GetUsagesEx", "HidP_GetValueCaps", "HidP_GetVersionInternal",
    "HidP_InitializeReportForID", "HidP_MaxDataListLength", "HidP_MaxUsageListLength", "HidP_SetButtonArray", "HidP_SetData",
    "HidP_SetScaledUsageValue", "HidP_SetUsageValue", "HidP_SetUsageValueArray", "HidP_SetUsages", "HidP_TranslateUsagesToI8042ScanCodes",
    "HidP_UnsetUsages", "HidP_UsageListDifference"
]

with open("proxy.h", "w") as f:
    f.write("#pragma once\n#include <windows.h>\nvoid SetupProxy();\n")

with open("proxy.cpp", "w") as f:
    f.write("#include \"pch.h\"\n#include \"proxy.h\"\n#include <windows.h>\n\n")
    f.write("extern \"C\" FARPROC p_procs[%d] = {0};\n\n" % len(funcs))
    f.write("void SetupProxy() {\n")
    f.write("    TCHAR path[MAX_PATH];\n")
    f.write("    GetSystemDirectory(path, MAX_PATH);\n")
    f.write("    lstrcat(path, TEXT(\"\\\\hid.dll\"));\n")
    f.write("    HMODULE hMod = LoadLibrary(path);\n")
    f.write("    if (!hMod) return;\n\n")
    for i, func in enumerate(funcs):
        f.write(f"    p_procs[{i}] = GetProcAddress(hMod, \"{func}\");\n")
    f.write("}\n\n")

    f.write("#ifndef _WIN64\n")
    for i, func in enumerate(funcs):
        f.write(f"extern \"C\" __declspec(naked) void {func}_wrapper() {{ __asm {{ jmp dword ptr [p_procs + {i*4}] }} }}\n")
        f.write(f"#pragma comment(linker, \"/export:{func}={func}_wrapper,@{i+1}\")\n")
    f.write("#else\n")
    for i, func in enumerate(funcs):
        f.write(f"extern \"C\" void {func}_wrapper();\n")
        f.write(f"#pragma comment(linker, \"/export:{func}={func}_wrapper,@{i+1}\")\n")
    f.write("#endif\n")

with open("proxy_x64.asm", "w") as f:
    f.write(".data\n")
    f.write("extern p_procs:QWORD\n")
    f.write(".code\n")
    for i, func in enumerate(funcs):
        f.write(f"{func}_wrapper proc\n")
        f.write(f"    jmp qword ptr [p_procs + {i*8}]\n")
        f.write(f"{func}_wrapper endp\n")
    f.write("end\n")
