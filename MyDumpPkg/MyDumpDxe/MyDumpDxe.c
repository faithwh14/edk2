// #include <stdint.h>
// #include <stdio.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Guid/GlobalVariable.h>

STATIC VOID GetTimeoutVarPrintOut(VOID) {
  DEBUG((DEBUG_INFO, "[MyDump] This is GetTimeoutVarPrintOut Function\n"));

  EFI_STATUS Status;
  UINT16 Timeout = 0;
  UINTN Size = sizeof(Timeout);
  UINT32 Attr = 0;

  Status = gRT->GetVariable(L"Timeout", &gEfiGlobalVariableGuid, &Attr, &Size, &Timeout);
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_INFO, "[MyDump] Timeout: %r\n", Status));
    return;
  }
  DEBUG((DEBUG_INFO, "[MyDump] Timeout=%u Attr=0x%x Size=%u\n", Timeout, Attr, (UINT32)Size));
}

STATIC VOID GetProtocolPrintOut(VOID) {
  DEBUG((DEBUG_ERROR, "[MyDump] This is GetProtocolPrintOut Function\n"));
}

EFI_STATUS
EFIAPI
MyDumpEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
  GetTimeoutVarPrintOut();
  GetProtocolPrintOut();

  return EFI_SUCCESS;
}
