// dllmain.cpp : 定义 DLL 应用程序的入口点。
#define NOMINMAX
#include "proxy.h"
#include "log.h"
#include "windows.h"
#include "MinHook.h"
#include <intrin.h>
#include <climits>
#include <cstring>
#include <iostream>

#include <algorithm>
#include <utility>
#include <utility/Pattern.hpp>
#include <utility/Patch.hpp>
#include <utility/Scan.hpp>

// 全局句柄
HMODULE g_hGameAssembly = NULL;
HMODULE g_hUnityPlayer = NULL;

std::vector<std::string> g_il2cppFuncNames = {
    "il2cpp_init",
    "il2cpp_init_utf16",
    "il2cpp_shutdown",
    "il2cpp_set_config_dir",
    "il2cpp_set_data_dir",
    "il2cpp_set_temp_dir",
    "il2cpp_set_commandline_arguments",
    "il2cpp_set_commandline_arguments_utf16",
    "il2cpp_set_config_utf16",
    "il2cpp_set_config",
    "il2cpp_set_memory_callbacks",
    "il2cpp_get_corlib",
    "il2cpp_add_internal_call",
    "il2cpp_resolve_icall",
    "il2cpp_alloc",
    "il2cpp_free",
    "il2cpp_array_class_get",
    "il2cpp_array_length",
    "il2cpp_array_get_byte_length",
    "il2cpp_array_new",
    "il2cpp_array_new_specific",
    "il2cpp_array_new_full",
    "il2cpp_bounded_array_class_get",
    "il2cpp_array_element_size",
    "il2cpp_assembly_get_image",
    "il2cpp_class_for_each",
    "il2cpp_class_enum_basetype",
    "il2cpp_class_is_inited",
    "il2cpp_class_is_generic",
    "il2cpp_class_is_inflated",
    "il2cpp_class_is_assignable_from",
    "il2cpp_class_is_subclass_of",
    "il2cpp_class_has_parent",
    "il2cpp_class_from_il2cpp_type",
    "il2cpp_class_from_name",
    "il2cpp_class_from_system_type",
    "il2cpp_class_get_element_class",
    "il2cpp_class_get_events",
    "il2cpp_class_get_fields",
    "il2cpp_class_get_nested_types",
    "il2cpp_class_get_interfaces",
    "il2cpp_class_get_properties",
    "il2cpp_class_get_property_from_name",
    "il2cpp_class_get_field_from_name",
    "il2cpp_class_get_methods",
    "il2cpp_class_get_method_from_name",
    "il2cpp_class_get_name",
    "il2cpp_type_get_name_chunked",
    "il2cpp_class_get_namespace",
    "il2cpp_class_get_parent",
    "il2cpp_class_get_declaring_type",
    "il2cpp_class_instance_size",
    "il2cpp_class_num_fields",
    "il2cpp_class_is_valuetype",
    "il2cpp_class_value_size",
    "il2cpp_class_is_blittable",
    "il2cpp_class_get_flags",
    "il2cpp_class_is_abstract",
    "il2cpp_class_is_interface",
    "il2cpp_class_array_element_size",
    "il2cpp_class_from_type",
    "il2cpp_class_get_type",
    "il2cpp_class_get_type_token",
    "il2cpp_class_has_attribute",
    "il2cpp_class_is_enum",
    "il2cpp_class_get_image",
    "il2cpp_class_get_assemblyname",
    "il2cpp_class_get_rank",
    "il2cpp_class_get_data_size",
    "il2cpp_class_get_static_field_data",
    "il2cpp_class_get_bitmap_size",
    "il2cpp_class_get_bitmap",
    "il2cpp_stats_dump_to_file",
    "il2cpp_stats_get_value",
    "il2cpp_domain_get",
    "il2cpp_domain_assembly_open",
    "il2cpp_domain_get_assemblies",
    "il2cpp_raise_exception",
    "il2cpp_exception_from_name_msg",
    "il2cpp_get_exception_argument_null",
    "il2cpp_format_exception",
    "il2cpp_format_stack_trace",
    "il2cpp_unhandled_exception",
    "il2cpp_native_stack_trace",
    "il2cpp_field_get_flags",
    "il2cpp_field_get_name",
    "il2cpp_field_get_parent",
    "il2cpp_field_get_offset",
    "il2cpp_field_get_type",
    "il2cpp_field_get_value",
    "il2cpp_field_get_value_object",
    "il2cpp_field_has_attribute",
    "il2cpp_field_set_value",
    "il2cpp_field_static_get_value",
    "il2cpp_field_static_set_value",
    "il2cpp_field_set_value_object",
    "il2cpp_field_is_literal",
    "il2cpp_gc_collect",
    "il2cpp_gc_collect_a_little",
    "il2cpp_gc_start_incremental_collection",
    "il2cpp_gc_disable",
    "il2cpp_gc_enable",
    "il2cpp_gc_is_disabled",
    "il2cpp_gc_set_mode",
    "il2cpp_gc_get_max_time_slice_ns",
    "il2cpp_gc_set_max_time_slice_ns",
    "il2cpp_gc_is_incremental",
    "il2cpp_gc_get_used_size",
    "il2cpp_gc_get_heap_size",
    "il2cpp_gc_wbarrier_set_field",
    "il2cpp_gc_has_strict_wbarriers",
    "il2cpp_gc_set_external_allocation_tracker",
    "il2cpp_gc_set_external_wbarrier_tracker",
    "il2cpp_gc_foreach_heap",
    "il2cpp_stop_gc_world",
    "il2cpp_start_gc_world",
    "il2cpp_gc_alloc_fixed",
    "il2cpp_gc_free_fixed",
    "il2cpp_gchandle_new",
    "il2cpp_gchandle_new_weakref",
    "il2cpp_gchandle_get_target",
    "il2cpp_gchandle_free",
    "il2cpp_gchandle_foreach_get_target",
    "il2cpp_object_header_size",
    "il2cpp_array_object_header_size",
    "il2cpp_offset_of_array_length_in_array_object_header",
    "il2cpp_offset_of_array_bounds_in_array_object_header",
    "il2cpp_allocation_granularity",
    "il2cpp_unity_liveness_allocate_struct",
    "il2cpp_unity_liveness_calculation_from_root",
    "il2cpp_unity_liveness_calculation_from_statics",
    "il2cpp_unity_liveness_finalize",
    "il2cpp_unity_liveness_free_struct",
    "il2cpp_method_get_return_type",
    "il2cpp_method_get_declaring_type",
    "il2cpp_method_get_name",
    "il2cpp_method_get_from_reflection",
    "il2cpp_method_get_object",
    "il2cpp_method_is_generic",
    "il2cpp_method_is_inflated",
    "il2cpp_method_is_instance",
    "il2cpp_method_get_param_count",
    "il2cpp_method_get_param",
    "il2cpp_method_get_class",
    "il2cpp_method_has_attribute",
    "il2cpp_method_get_flags",
    "il2cpp_method_get_token",
    "il2cpp_method_get_param_name",
    "il2cpp_property_get_flags",
    "il2cpp_property_get_get_method",
    "il2cpp_property_get_set_method",
    "il2cpp_property_get_name",
    "il2cpp_property_get_parent",
    "il2cpp_object_get_class",
    "il2cpp_object_get_size",
    "il2cpp_object_get_virtual_method",
    "il2cpp_object_new",
    "il2cpp_object_unbox",
    "il2cpp_value_box",
    "il2cpp_monitor_enter",
    "il2cpp_monitor_try_enter",
    "il2cpp_monitor_exit",
    "il2cpp_monitor_pulse",
    "il2cpp_monitor_pulse_all",
    "il2cpp_monitor_wait",
    "il2cpp_monitor_try_wait",
    "il2cpp_runtime_invoke",
    "il2cpp_runtime_invoke_convert_args",
    "il2cpp_runtime_class_init",
    "il2cpp_runtime_object_init",
    "il2cpp_runtime_object_init_exception",
    "il2cpp_runtime_unhandled_exception_policy_set",
    "il2cpp_string_length",
    "il2cpp_string_chars",
    "il2cpp_string_new",
    "il2cpp_string_new_len",
    "il2cpp_string_new_utf16",
    "il2cpp_string_new_wrapper",
    "il2cpp_string_intern",
    "il2cpp_string_is_interned",
    "il2cpp_thread_current",
    "il2cpp_thread_attach",
    "il2cpp_thread_detach",
    "il2cpp_thread_get_all_attached_threads",
    "il2cpp_is_vm_thread",
    "il2cpp_current_thread_walk_frame_stack",
    "il2cpp_thread_walk_frame_stack",
    "il2cpp_current_thread_get_top_frame",
    "il2cpp_thread_get_top_frame",
    "il2cpp_current_thread_get_frame_at",
    "il2cpp_thread_get_frame_at",
    "il2cpp_current_thread_get_stack_depth",
    "il2cpp_thread_get_stack_depth",
    "il2cpp_override_stack_backtrace",
    "il2cpp_type_get_object",
    "il2cpp_type_get_type",
    "il2cpp_type_get_class_or_element_class",
    "il2cpp_type_get_name",
    "il2cpp_type_is_byref",
    "il2cpp_type_get_attrs",
    "il2cpp_type_equals",
    "il2cpp_type_get_assembly_qualified_name",
    "il2cpp_type_is_static",
    "il2cpp_type_is_pointer_type",
    "il2cpp_image_get_assembly",
    "il2cpp_image_get_name",
    "il2cpp_image_get_filename",
    "il2cpp_image_get_entry_point",
    "il2cpp_image_get_class_count",
    "il2cpp_image_get_class",
    "il2cpp_capture_memory_snapshot",
    "il2cpp_free_captured_memory_snapshot",
    "il2cpp_set_find_plugin_callback",
    "il2cpp_register_log_callback",
    "il2cpp_debugger_set_agent_options",
    "il2cpp_is_debugger_attached",
    "il2cpp_register_debugger_agent_transport",
    "il2cpp_debug_get_method_info",
    "il2cpp_unity_install_unitytls_interface",
    "il2cpp_custom_attrs_from_class",
    "il2cpp_custom_attrs_from_method",
    "il2cpp_custom_attrs_get_attr",
    "il2cpp_custom_attrs_has_attr",
    "il2cpp_custom_attrs_construct",
    "il2cpp_custom_attrs_free",
    "il2cpp_class_set_userdata",
    "il2cpp_class_get_userdata_offset",
    "il2cpp_set_default_thread_affinity",
    "il2cpp_unity_set_android_network_up_state_func",
};

static std::optional<std::pair< uint8_t*, size_t>> FindSection(HMODULE module, const std::string_view& sectionName)
{
	auto* base = (uint8_t*)module;
	auto* pDos = (PIMAGE_DOS_HEADER)base;
	if (pDos->e_magic != IMAGE_DOS_SIGNATURE) {
		LOG_WARN("FindSection: invalid DOS signature in module 0x%p", module);
		return std::nullopt;
	}
	auto* pNt = (PIMAGE_NT_HEADERS)(base + pDos->e_lfanew);
	if (pNt->Signature != IMAGE_NT_SIGNATURE) {
		LOG_WARN("FindSection: invalid NT signature in module 0x%p", module);
		return std::nullopt;
	}
	auto* pSection = IMAGE_FIRST_SECTION(pNt);
	for (WORD i = 0; i < pNt->FileHeader.NumberOfSections; i++)
	{
		if (memcmp(pSection[i].Name, sectionName.data(), sectionName.size()) == 0)
			return std::make_pair(base + pSection[i].VirtualAddress, pSection[i].Misc.VirtualSize);
	}
	LOG_VERBOSE("FindSection: section '%.*s' not found in module 0x%p",
	            (int)sectionName.size(), sectionName.data(), module);
	return std::nullopt;
}

// 字符串→导出函数绑定
struct ExportedFuncBinding
{
    const char* pName;      // .rdata 中的字符串指针
    uintptr_t globalVarAddr;    // cs:qword_XXXXXXXX 全局变量地址
    size_t orderIndex;          // 函数内的出现顺序
};

// 通过字符串引用定位函数:
// 1. 在 .rdata 搜索字符串
// 2. 找引用此字符串第一条字节的 XREF (movups xmm0, cs:...)
// 3. 向下找第一个 call 指令
// 4. 返回 call 的目标地址
static uintptr_t FindFunctionByStringXref(HMODULE module, const std::string& str)
{
    using namespace utility;

    // Step 0: 找rdata段
    auto rDataSection = FindSection(module, ".rdata");
    if (!rDataSection.has_value()) {
        LOG_WARN("FindFunctionByStringXref: .rdata section not found in module 0x%p", module);
        return 0;
    }

    // Step 1: 在模块中搜索以 null 结尾的字符串 (在 .rdata)
    auto strAddr = scan_string((uintptr_t)rDataSection->first, (size_t)rDataSection->second, str, true);
    if (!strAddr) {
        LOG_WARN("FindFunctionByStringXref: string '%s' not found in .rdata", str.c_str());
        return 0;
    }
    LOG_VERBOSE("FindFunctionByStringXref: found '%s' at 0x%p", str.c_str(), *strAddr);

    // Step 2: 搜索引用此地址的位移 (movups xmm0, xmmword ptr cs:...)
    auto dispAddr = scan_displacement_reference(module, *strAddr);
    if (!dispAddr) {
        LOG_WARN("FindFunctionByStringXref: no displacement reference to 0x%p", *strAddr);
        return 0;
    }

    // Step 3: 找到包含此位移的指令起始地址
    auto resolved = resolve_instruction(*dispAddr);
    if (!resolved) {
        LOG_WARN("FindFunctionByStringXref: failed to resolve instruction at 0x%p", *dispAddr);
        return 0;
    }

    // Step 4: 从此指令开始向下扫描第一个 call
    auto callAddr = scan_opcode(resolved->addr, 200, 0xE8);
    if (!callAddr) {
        LOG_WARN("FindFunctionByStringXref: no call instruction found after 0x%p", resolved->addr);
        return 0;
    }

    // Step 5: 解析 call rel32 的目标地址
    // call 指令: E8 xx xx xx xx (5字节), 位移在 callAddr+1
    auto funcAddr = calculate_absolute(*callAddr + 1);
    LOG_VERBOSE("FindFunctionByStringXref: resolved function at 0x%p", funcAddr);
    return funcAddr;
}

// 扫描函数内所有 "lea string → call → mov cs:qword, rax" 模式
// 返回按 globalVarAddr 排序的结果
static std::vector<ExportedFuncBinding> ScanIl2CppBinding()
{
    using namespace utility;

    std::vector<ExportedFuncBinding> result;

    LOG_INFO("ScanIl2CppBinding: searching for IL2CPP export bindings...");
	auto funcAddr = FindFunctionByStringXref(g_hUnityPlayer, "GameAssembly.dll");
    if (funcAddr == 0) {
        LOG_ERROR("ScanIl2CppBinding: failed to locate binding function via 'GameAssembly.dll' xref");
        return result;
    }
    LOG_VERBOSE("ScanIl2CppBinding: binding function at 0x%p", funcAddr);

    auto bounds = determine_function_bounds(funcAddr);
    if (!bounds) {
        LOG_ERROR("ScanIl2CppBinding: failed to determine function bounds for 0x%p", funcAddr);
        return result;
    }

    auto rDataSection = FindSection(g_hUnityPlayer, ".rdata");
    if (!rDataSection.has_value()) {
        LOG_ERROR("ScanIl2CppBinding: .rdata section not found in UnityPlayer");
        return result;
    }

    auto [rdataStart, rdataSize] = rDataSection.value();
    auto rdataEnd = rdataStart + rdataSize;

    uintptr_t ip = bounds->start;
    uintptr_t end = bounds->end;
    uintptr_t lastStringAddr = 0;

    while (ip < end)
    {
        INSTRUX ix{};
        auto status = NdDecodeEx(&ix, (uint8_t*)ip, (uint32_t)(end - ip), ND_CODE_64, ND_DATA_64);
        if (!ND_SUCCESS(status))
        {
            ip++;
            continue;
        }

        // 匹配 LEA reg, [rip+disp] — 加载 .rdata 字符串地址
        if (ix.Instruction == ND_INS_LEA && ix.IsRipRelative)
        {
            auto target = resolve_displacement(ip, &ix);
            if (target && *target >= (uintptr_t)rdataStart && *target < (uintptr_t)rdataEnd)
            {
                // 启发式: 目标在 .rdata 中的大概率是字符串引用
                if (!IsBadReadPtr((void*)*target, 1))
                    lastStringAddr = *target;
            }
        }

        // 匹配 mov [rip+disp], rax (48 89 05 ?? ?? ?? ??)
        // 将返回值存入全局变量 cs:qword_XXXXXXXX
        if (ix.Instruction == ND_INS_MOV && ix.IsRipRelative && lastStringAddr != 0)
        {
            auto* raw = (uint8_t*)ip;
            if (raw[0] == 0x48 && raw[1] == 0x89 && raw[2] == 0x05)
            {
                auto globalAddr = resolve_displacement(ip, &ix);
                if (globalAddr)
                {
                    result.push_back({
                        (const char*)lastStringAddr,
                        *globalAddr,
                        result.size()
                    });
                    LOG_VERBOSE("ScanIl2CppBinding: bound '%s' -> qword_0x%llX",
                                (const char*)lastStringAddr, *globalAddr);
                    lastStringAddr = 0;
                }
            }
        }

        ip += ix.Length;
    }

    // 按全局变量地址排序
    std::sort(result.begin(), result.end(),
        [](const ExportedFuncBinding& a, const ExportedFuncBinding& b) {
            return a.globalVarAddr < b.globalVarAddr;
        });

    LOG_INFO("ScanIl2CppBinding: found %zu obfuscated export bindings", result.size());
    return result;
}

static std::vector<ExportedFuncBinding> g_gameIl2CppFuncBindings;

// 辅助函数：在指定基址之后的 2GB 范围内分配内存，确保 64 位下 32位 RVA 的绝对安全
static void* VirtualAllocNear(uintptr_t base, size_t size)
{
    SYSTEM_INFO si;
    GetSystemInfo(&si);

    // 从 base 往后找，按分配粒度对齐 (通常是 64KB)
    uintptr_t startAddr = (base + 0x10000) & ~(uintptr_t)(si.dwAllocationGranularity - 1);
    uintptr_t maxAddr = base + 0x7FFFFFFF; // 限制在 +2GB 范围内

    for (uintptr_t addr = startAddr; addr < maxAddr; addr += si.dwAllocationGranularity)
    {
        void* p = VirtualAlloc((void*)addr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (p) return p;
    }
    LOG_ERROR("VirtualAllocNear: failed to allocate %zu bytes near 0x%p (scanned +2GB range)", size, base);
    return nullptr;
}

static void RestoreIl2CppExportsAndPatchPlayer()
{
    LOG_INFO("RestoreIl2CppExportsAndPatchPlayer: starting...");

    // 1. 扫描所有被混淆的导出绑定
    g_gameIl2CppFuncBindings = ScanIl2CppBinding();
    if (g_gameIl2CppFuncBindings.empty()) {
        LOG_WARN("RestoreIl2CppExportsAndPatchPlayer: no bindings found, skipping export restore");
        return;
    }

    size_t newCount = std::min(g_gameIl2CppFuncBindings.size(), g_il2cppFuncNames.size());
    if (newCount == 0) {
        LOG_WARN("RestoreIl2CppExportsAndPatchPlayer: newCount is 0, skipping");
        return;
    }
    LOG_INFO("RestoreIl2CppExportsAndPatchPlayer: restoring %zu exports", newCount);

    // 2. 解析现有 PE 导出表
    auto* base = (uint8_t*)g_hGameAssembly;
    auto* pDos = (PIMAGE_DOS_HEADER)base;
    if (pDos->e_magic != IMAGE_DOS_SIGNATURE) {
        LOG_ERROR("RestoreIl2CppExportsAndPatchPlayer: invalid DOS signature in GameAssembly");
        return;
    }
    auto* pNt = (PIMAGE_NT_HEADERS)(base + pDos->e_lfanew);
    if (pNt->Signature != IMAGE_NT_SIGNATURE) {
        LOG_ERROR("RestoreIl2CppExportsAndPatchPlayer: invalid NT signature in GameAssembly");
        return;
    }

    auto& exportDataDir = pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    if (exportDataDir.VirtualAddress == 0 || exportDataDir.Size == 0) {
        LOG_ERROR("RestoreIl2CppExportsAndPatchPlayer: GameAssembly has no export directory");
        return;
    }

    auto* pOldExport = (IMAGE_EXPORT_DIRECTORY*)(base + exportDataDir.VirtualAddress);
    DWORD* oldFuncs = (DWORD*)(base + pOldExport->AddressOfFunctions);
    DWORD* oldNames = (DWORD*)(base + pOldExport->AddressOfNames);
    WORD* oldOrdinals = (WORD*)(base + pOldExport->AddressOfNameOrdinals);

    DWORD oldFuncCount = pOldExport->NumberOfFunctions;
    DWORD oldNameCount = pOldExport->NumberOfNames;
    DWORD totalFuncs = oldFuncCount + (DWORD)newCount;
    DWORD totalNames = oldNameCount + (DWORD)newCount;
    LOG_VERBOSE("RestoreIl2CppExportsAndPatchPlayer: old exports: %u functions, %u names", oldFuncCount, oldNameCount);

    // 3. 计算名字字符串总大小
    size_t namesStrTotal = 0;
    for (size_t i = 0; i < newCount; i++)
        namesStrTotal += g_il2cppFuncNames[i].size() + 1;

    // 4. 分配新导出表内存 (使用就近分配！)
    size_t allocSize = sizeof(IMAGE_EXPORT_DIRECTORY)
        + totalFuncs * sizeof(DWORD)
        + totalNames * sizeof(DWORD)
        + totalNames * sizeof(WORD)
        + namesStrTotal;

    // 必须确保内存分配在基址后方，且未超出 32 位 RVA 限制
    auto* pNewBase = (uint8_t*)VirtualAllocNear((uintptr_t)base, allocSize);
    if (!pNewBase)
    {
        // 如果分配失败，说明附近没有足够内存，无法安全修改导出表
        LOG_ERROR("RestoreIl2CppExportsAndPatchPlayer: VirtualAllocNear failed for %zu bytes near base 0x%p",
                  allocSize, base);
        return;
    }
    LOG_VERBOSE("RestoreIl2CppExportsAndPatchPlayer: new export table allocated at 0x%p (RVA=0x%lX, size=%zu)",
                pNewBase, (DWORD)(pNewBase - base), allocSize);

    DWORD newBaseRVA = (DWORD)(pNewBase - base);

    // 布局: [ExportDir][Funcs][Names][Ordinals][NameStrings]
    auto* pNewExport = (IMAGE_EXPORT_DIRECTORY*)pNewBase;
    auto* newFuncs = (DWORD*)(pNewExport + 1);
    auto* newNames = newFuncs + totalFuncs;
    auto* newOrdinals = (WORD*)(newNames + totalNames);
    auto* nameStrs = (uint8_t*)(newOrdinals + totalNames);

    // 5. 复制导出目录头 + 旧数据
    memcpy(pNewExport, pOldExport, sizeof(IMAGE_EXPORT_DIRECTORY));
    memcpy(newFuncs, oldFuncs, oldFuncCount * sizeof(DWORD));
    memcpy(newNames, oldNames, oldNameCount * sizeof(DWORD));
    memcpy(newOrdinals, oldOrdinals, oldNameCount * sizeof(WORD));

    // 6. 追加新导出
    size_t strOffset = 0;
    size_t restoredCount = 0;
    for (size_t i = 0; i < newCount; i++)
    {
        // 用混淆名从现有导出表获取函数指针
        auto funcPtr = (uintptr_t)GetProcAddress(g_hGameAssembly, g_gameIl2CppFuncBindings[i].pName);
        if (!funcPtr) {
            LOG_WARN("RestoreIl2CppExportsAndPatchPlayer: GetProcAddress failed for obfuscated name '%s'",
                     g_gameIl2CppFuncBindings[i].pName);
            continue;
        }

        DWORD funcRVA = (DWORD)(funcPtr - (uintptr_t)base);
        newFuncs[oldFuncCount + i] = funcRVA;

        // 写入正确名字字符串
        const auto& name = g_il2cppFuncNames[i];
        memcpy(nameStrs + strOffset, name.c_str(), name.size() + 1);
        DWORD nameRVA = newBaseRVA + (DWORD)((nameStrs + strOffset) - pNewBase);
        newNames[oldNameCount + i] = nameRVA;

        // 覆盖UnityPlayer中的原函数名
        DWORD oldProtectHeader;
		VirtualProtect((void*)g_gameIl2CppFuncBindings[i].pName, name.size() + 1, PAGE_EXECUTE_READWRITE, &oldProtectHeader);
        memcpy((char *)g_gameIl2CppFuncBindings[i].pName, name.c_str(), name.size() + 1);
		VirtualProtect((void*)g_gameIl2CppFuncBindings[i].pName, name.size() + 1, oldProtectHeader, &oldProtectHeader);

        newOrdinals[oldNameCount + i] = (WORD)(oldFuncCount + i);
        strOffset += name.size() + 1;
        restoredCount++;
    }
    LOG_INFO("RestoreIl2CppExportsAndPatchPlayer: %zu/%zu exports restored", restoredCount, newCount);

    // 7. 按名字排序
    {
        std::vector<size_t> indices(totalNames);
        for (size_t i = 0; i < totalNames; i++) indices[i] = i;

        auto getName = [&](size_t idx) -> const char* {
            DWORD rva = newNames[idx];
            return (const char*)(base + rva);
            };

        std::sort(indices.begin(), indices.end(),
            [&](size_t a, size_t b) { return strcmp(getName(a), getName(b)) < 0; });

        std::vector<DWORD> sortedNames(totalNames);
        std::vector<WORD>  sortedOrdinals(totalNames);
        for (size_t i = 0; i < totalNames; i++)
        {
            sortedNames[i] = newNames[indices[i]];
            sortedOrdinals[i] = newOrdinals[indices[i]];
        }
        memcpy(newNames, sortedNames.data(), totalNames * sizeof(DWORD));
        memcpy(newOrdinals, sortedOrdinals.data(), totalNames * sizeof(WORD));
    }

    // 8. 更新导出目录指针
    pNewExport->AddressOfFunctions = newBaseRVA + sizeof(IMAGE_EXPORT_DIRECTORY);
    pNewExport->AddressOfNames = newBaseRVA + sizeof(IMAGE_EXPORT_DIRECTORY) + totalFuncs * sizeof(DWORD);
    pNewExport->AddressOfNameOrdinals = newBaseRVA + sizeof(IMAGE_EXPORT_DIRECTORY) + (totalFuncs + totalNames) * sizeof(DWORD);
    pNewExport->NumberOfFunctions = totalFuncs;
    pNewExport->NumberOfNames = totalNames;

    // 为了安全，将构造好的导出表设为只读 (非必需，但更符合 PE 规范)
    DWORD oldProtectData;
    VirtualProtect(pNewBase, allocSize, PAGE_READONLY, &oldProtectData);

    // 9. 修改 PE 头中的导出表 RVA
    DWORD oldProtectHeader;
    VirtualProtect(&exportDataDir, sizeof(exportDataDir), PAGE_READWRITE, &oldProtectHeader);

    // 如果原 DLL 包含转发导出 (Forwarded Exports)，改变这里的 Size 会破坏系统判定。
    // UnityPlayer 极少有转发，但如果是其他模块，必须修改转发逻辑。这里保持原逻辑不变。
    exportDataDir.VirtualAddress = newBaseRVA;
    exportDataDir.Size = (DWORD)allocSize;

    VirtualProtect(&exportDataDir, sizeof(exportDataDir), oldProtectHeader, &oldProtectHeader);

    // 验证
	auto found = GetProcAddress(g_hGameAssembly, "il2cpp_init");
    if (found) {
        LOG_INFO("RestoreIl2CppExportsAndPatchPlayer: verification OK - il2cpp_init resolved at 0x%p", found);
    } else {
        LOG_ERROR("RestoreIl2CppExportsAndPatchPlayer: verification FAILED - il2cpp_init not resolved!");
    }
}

static void InstallHooks()
{
    LOG_INFO("InstallHooks: initializing MinHook...");
    if (MH_Initialize() != MH_OK) {
        LOG_ERROR("InstallHooks: MH_Initialize failed");
        return;
    }
    LOG_INFO("InstallHooks: MinHook initialized successfully");
}

static void UninstallHooks()
{
    LOG_INFO("UninstallHooks: disabling hooks and uninitializing MinHook...");
    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();
    LOG_INFO("UninstallHooks: done");
}

// 使用 kananlib Pattern 替代手动 pattern/mask 数组扫描
static void PatchDllDetection(uint8_t* pTextStart, size_t textSize)
{
    using namespace utility;

    // IDA 风格特征码: 4C 8B ?? ?? ?? 85 ?? 0F 84 ?? ?? ?? ?? 0F 57 C0 0F 11 ?? ?? 4C 89 ?? ??
    Pattern pat("4C 8B ? ? ? 85 ? 0F 84 ? ? ? ? 0F 57 C0 0F 11 ? ? 4C 89 ? ?");

    if (auto result = pat.find((uintptr_t)pTextStart, textSize))
    {
        // patch 偏移 7 处的条件跳转 (0F 84 ?? ?? ?? ??) 为无条件跳转: NOP + JMP
        // patch() 内部自动处理 VirtualProtect + FlushInstructionCache
        Patch::patch(*result + 7, { 0x90, 0xE9 });
        LOG_INFO("PatchDllDetection: patched conditional jump -> unconditional at 0x%p (offset +7)", *result);
    }
    else
    {
        LOG_WARN("PatchDllDetection: pattern not found in .text (size=%zu)", textSize);
    }
}

// 使用 kananlib Pattern 扫描 .text 段，匹配全部出现并 patch 为 NOP
static void PatchTextSectionNop(uint8_t* pTextStart, size_t textSize)
{
    using namespace utility;

    // 特征码: C7 04 25 00 00 00 00 D1 EA 0D 00 (11 字节)
    Pattern pat("C7 04 25 00 00 00 00 D1 EA 0D 00");

    uintptr_t current = (uintptr_t)pTextStart;
    size_t remaining = textSize;
    size_t patchCount = 0;

    while (auto result = pat.find(current, remaining))
    {
        // 11 字节全部 patch 为 NOP，patch() 内部自动处理内存保护
        Patch::patch(*result, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 });
        LOG_VERBOSE("PatchTextSectionNop: patched 11 bytes NOP at 0x%p (#%zu)", *result, ++patchCount);

        auto offset = *result - current;
        current = *result + 1;
        remaining -= (offset + 1);
    }

    if (patchCount > 0) {
        LOG_INFO("PatchTextSectionNop: %zu location(s) patched", patchCount);
    } else {
        LOG_WARN("PatchTextSectionNop: pattern not found in .text");
    }
}

// 在 GameAssembly.dll 的 .text 段中搜索并 patch 特征码
static void PatchGameAssembly()
{
    LOG_INFO("PatchGameAssembly: searching .text section...");
    auto section = FindSection(g_hGameAssembly, ".text");
    if (!section.has_value()) {
        LOG_ERROR("PatchGameAssembly: .text section not found in GameAssembly");
        return;
    }

    auto [pTextStart, textSize] = section.value();
    if (!pTextStart || textSize == 0) {
        LOG_ERROR("PatchGameAssembly: .text section is empty");
        return;
    }
    LOG_INFO("PatchGameAssembly: .text at 0x%p, size=%zu", pTextStart, textSize);

    PatchDllDetection(pTextStart, textSize);
    PatchTextSectionNop(pTextStart, textSize);
    LOG_INFO("PatchGameAssembly: done");
}

#pragma region Global-Metadata restore
static void PrepareGlobalMetadataRestore()
{

}
#pragma endregion

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        // 初始化日志: 日志文件写在 DLL 同目录
        {
            char logPath[MAX_PATH];
            GetModuleFileNameA(hModule, logPath, MAX_PATH);
            char* lastSlash = strrchr(logPath, '\\');
            if (lastSlash) {
                strcpy_s(lastSlash + 1, MAX_PATH - (lastSlash + 1 - logPath), "Fushi.log");
            }
            LogInit(logPath);
        }
        LOG_INFO("DLL_PROCESS_ATTACH: starting initialization...");

        SetupProxy();
        LOG_INFO("DLL_PROCESS_ATTACH: proxy setup complete");

        g_hGameAssembly = LoadLibraryA("GameAssembly.dll");
        g_hUnityPlayer = LoadLibraryA("UnityPlayer.dll");
        LOG_INFO("DLL_PROCESS_ATTACH: GameAssembly.dll @ 0x%p, UnityPlayer.dll @ 0x%p",
                 g_hGameAssembly, g_hUnityPlayer);

        if (!g_hGameAssembly || !g_hUnityPlayer) {
            LOG_FATAL("DLL_PROCESS_ATTACH: failed to load required DLL(s) - aborting init");
            break;
        }

        PatchGameAssembly();
        RestoreIl2CppExportsAndPatchPlayer();
        PrepareGlobalMetadataRestore();
        InstallHooks();
        LOG_INFO("DLL_PROCESS_ATTACH: initialization complete");
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        LOG_INFO("DLL_PROCESS_DETACH: shutting down...");
        UninstallHooks();
        LogShutdown();
        break;
    }
    return true;
}
