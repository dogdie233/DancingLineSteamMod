// dllmain.cpp : 定义 DLL 应用程序的入口点。
#include "proxy.h"
#include <psapi.h>
#include "windows.h"
#include "MinHook.h"
#include <intrin.h>
#include <climits>

#pragma comment(lib, "psapi.lib")

// 全局句柄
static HMODULE g_hGameAssembly = NULL;
static HMODULE g_hUnityPlayer = NULL;

static void InstallHooks()
{
    // 初始化 MinHook
    if (MH_Initialize() != MH_OK)
        return;
}

static void UninstallHooks()
{
    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();
}

static void PatchDllDetection(BYTE* pTextStart, BYTE* pTextEnd)
{
    // 搜索特征码: 4C 8B ?? ?? ?? 85 ?? 0F 84 ?? ?? ?? ?? 0F 57 C0 0F 11 ?? ?? 4C 89 ?? ??
    // ?? 表示通配符，匹配任意字节
    BYTE pattern[] = {
        0x4C, 0x8B, 0x00, 0x00,           // 4C 8B ?? ??
        0x00, 0x85, 0x00,                 // ?? 85 ??
        0x0F, 0x84, 0x00, 0x00, 0x00, 0x00, // 0F 84 ?? ?? ?? ??
        0x0F, 0x57, 0xC0,                 // 0F 57 C0
        0x0F, 0x11, 0x00, 0x00,           // 0F 11 ?? ??
        0x4C, 0x89, 0x00, 0x00            // 4C 89 ?? ??
    };
    BYTE mask[] = {
        0xFF, 0xFF, 0x00, 0x00,           // 4C 8B ?? ??
        0x00, 0xFF, 0x00,                 // ?? 85 ??
        0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, // 0F 84 ?? ?? ?? ??
        0xFF, 0xFF, 0xFF,                 // 0F 57 C0
        0xFF, 0xFF, 0x00, 0x00,           // 0F 11 ?? ??
        0xFF, 0xFF, 0x00, 0x00            // 4C 89 ?? ??
    };
    const SIZE_T patLen = sizeof(pattern);

    for (BYTE* p = pTextStart; p < pTextEnd - patLen; p++)
    {
        bool found = true;
        for (SIZE_T i = 0; i < patLen; i++)
        {
            if (mask[i] == 0x00) continue; // 通配符，跳过
            if (p[i] != pattern[i])
            {
                found = false;
                break;
            }
        }

        if (found)
        {
            // 找到了，patch 偏移 7 处的 6 字节 (0F 84 ?? ?? ?? ??)
            //std::cout << "Found pattern at: " << std::hex << (uintptr_t)p << std::dec << std::endl;
            DWORD oldProtect;
            BYTE* pInst = p + 7; // 0F 84 的位置
            if (VirtualProtect(pInst, 6, PAGE_EXECUTE_READWRITE, &oldProtect))
            {
                *pInst = 0x90; // nop
                *(pInst + 1) = 0xE9; // jmp
                VirtualProtect(pInst, 6, oldProtect, &oldProtect);
            }
            break; // 只 patch 第一个匹配
        }
    }
}

// 扫描 .text 段，匹配特征码 C7 04 25 00 00 00 00 D1 EA 0D 00，全部 patch 为 NOP
static void PatchTextSectionNop(BYTE* pTextStart, BYTE* pTextEnd)
{
    // 特征码: C7 04 25 00 00 00 00 D1 EA 0D 00 (11 字节)
    BYTE pattern[] = {
        0xC7, 0x04, 0x25, 0x00, 0x00, 0x00, 0x00, 0xD1, 0xEA, 0x0D, 0x00
    };
    // NOP 替换: 90 90 90 90 90 90 90 90 90 90 90 (11 字节)
    BYTE nop[] = {
        0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90
    };
    const SIZE_T patLen = sizeof(pattern);

    for (BYTE* p = pTextStart; p < pTextEnd - patLen; p++)
    {
        if (memcmp(p, pattern, patLen) == 0)
        {
            DWORD oldProtect;
            if (VirtualProtect(p, patLen, PAGE_EXECUTE_READWRITE, &oldProtect))
            {
                memcpy(p, nop, patLen);
                VirtualProtect(p, patLen, oldProtect, &oldProtect);
            }
        }
    }
}

// 在 GameAssembly.dll 的 .text 段中搜索并 patch 特征码
static void PatchGameAssembly()
{
    // 获取模块基址和大小
    MODULEINFO modInfo;
    if (!GetModuleInformation(GetCurrentProcess(), g_hGameAssembly, &modInfo, sizeof(modInfo)))
        return;

    BYTE* base = (BYTE*)modInfo.lpBaseOfDll;
    BYTE* modEnd = base + modInfo.SizeOfImage;

    // 解析 PE 头，定位 .text 段
    PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)base;
    if (pDos->e_magic != IMAGE_DOS_SIGNATURE)
        return;

    PIMAGE_NT_HEADERS pNt = (PIMAGE_NT_HEADERS)(base + pDos->e_lfanew);
    if (pNt->Signature != IMAGE_NT_SIGNATURE)
        return;

    // 查找 .text 段
    PIMAGE_SECTION_HEADER pSection = IMAGE_FIRST_SECTION(pNt);
    BYTE* pTextStart = NULL;
    SIZE_T textSize = 0;
    for (WORD i = 0; i < pNt->FileHeader.NumberOfSections; i++)
    {
        if (memcmp(pSection[i].Name, ".text", 5) == 0)
        {
            pTextStart = base + pSection[i].VirtualAddress;
            textSize = pSection[i].Misc.VirtualSize;
            break;
        }
    }

    if (!pTextStart || textSize == 0)
        return;

    BYTE* pTextEnd = pTextStart + textSize;
	//std::cout << "GameAssembly.dll .text section: " << std::hex << (uintptr_t)pTextStart << " - " << (uintptr_t)pTextEnd << std::dec << std::endl;

    PatchDllDetection(pTextStart, pTextEnd);
    PatchTextSectionNop(pTextStart, pTextEnd);
}

static void InjectGameAssembly()
{
    g_hGameAssembly = LoadLibraryA("GameAssembly.dll");
    g_hUnityPlayer = LoadLibraryA("UnityPlayer.dll");
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        SetupProxy();
        InjectGameAssembly();

        if (!g_hGameAssembly) {
            break;
        }

        PatchGameAssembly();
        InstallHooks();
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        UninstallHooks();
        break;
    }
    return true;
}