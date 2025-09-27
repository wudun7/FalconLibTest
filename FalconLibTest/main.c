#include <Falcon.h>

#define PROCESS_QUERY_INFORMATION 0x400

typedef NTSTATUS(NTAPI* NtProtectVirtualMemoryPtr)(
	HANDLE ProcessHandle,
	PVOID* BaseAddress,
	PSIZE_T RegionSize,
	ULONG NewProtection,
	PULONG OldProtection
	);

HOOK_ENTRY he = { 0 };
NtProtectVirtualMemoryPtr OriginalNtProtectVirtualMemory;

NTKERNELAPI
UCHAR*
PsGetProcessImageFileName(
	__in PEPROCESS Process
);

VOID
DriverUnload(
	struct _DRIVER_OBJECT* DriverObject
)
{
	FalconUnload();

	if (he.isEnabled)
		MinUnHook(&he);


	DbgPrint("Driver Unloaded\n");
}



NTSTATUS
NTAPI
MyNtProtectVirtualMemory(
	HANDLE ProcessHandle,
	PVOID* BaseAddress,
	PSIZE_T RegionSize,
	ULONG NewProtection,
	PULONG OldProtection
)
{
	PVOID po = NULL;
	NTSTATUS st = ObReferenceObjectByHandle(ProcessHandle, PROCESS_QUERY_INFORMATION, *PsProcessType, KernelMode, &po, NULL);

	if (NT_SUCCESS(st))
	{
		PVOID id = PsGetProcessId(po);
		st = NeacGetProcessInfomation(id);

		if (NT_SUCCESS(st))
			DbgPrint("[FalconLibTest]: %s\n", PsGetProcessImageFileName(po));

		ObDereferenceObject(po);
	}

	return OriginalNtProtectVirtualMemory(ProcessHandle, BaseAddress, RegionSize, NewProtection, OldProtection);
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{

	DriverObject->DriverUnload = DriverUnload;

	FalconEntry();

	MinHook((ULONG64)NtApi.NtProtectVirtualMemory, \
			(ULONG64)MyNtProtectVirtualMemory, \
			(PVOID*)&OriginalNtProtectVirtualMemory, \
			&he);

	return STATUS_SUCCESS;
}