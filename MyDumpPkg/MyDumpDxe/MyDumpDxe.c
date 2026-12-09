#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Guid/GlobalVariable.h>


UINT16 mFrontPageTimeout;

EFI_STATUS
GetTimeoutVar(VOID)
{
  EFI_STATUS  Status;
  UINTN       Size;

  Size = sizeof(mFrontPageTimeout);

  Status = gRT->GetVariable(
    L"Timeout",
    &gEfiGlobalVariableGuid,
    NULL,
    &Size,
    &mFrontPageTimeout
  );
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "[MyDump] Get Timeout Failed %r\n", Status));
    return Status;
  }

  DEBUG((DEBUG_INFO, "[MyDump] Successfully Get the Timeout "
    "Variable Value %d\n", mFrontPageTimeout));

  return Status;
}

EFI_STATUS
SetTimeoutVar(VOID)
{
  EFI_STATUS    Status;
  UINT16  TargetTimeout;
  UINTN         Size;

  TargetTimeout = 10;
  Size = sizeof(TargetTimeout);

  Status = gRT->SetVariable(
    L"Timeout",
    &gEfiGlobalVariableGuid,
    EFI_VARIABLE_NON_VOLATILE |
      EFI_VARIABLE_BOOTSERVICE_ACCESS |
      EFI_VARIABLE_RUNTIME_ACCESS,
    Size,
    &TargetTimeout
  );
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "[MyDump] Set Timeout Failed %r\n", Status));
  }

  DEBUG((DEBUG_INFO, "[MyDump] Set Timeout to 10: %r\n", Status));

  return Status;
}

VOID
PrintOutError(VOID)
{
  DEBUG((DEBUG_ERROR, "[MyDump]: This is PrintOutError\n"));
}

VOID
PrintOutInfo(VOID)
{
  DEBUG((DEBUG_INFO, "[MyDump]: This is PrintOutInfo\n"));
}


EFI_STATUS
EFIAPI
MyDumpEntry(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE*  SystemTable
  )
{
  EFI_STATUS Status;

  PrintOutError();
  PrintOutInfo();

  Status = GetTimeoutVar();
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "[MyDump] Timeout not read (%r)\n", Status));
  }

  Status = SetTimeoutVar();
  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_ERROR, "[MyDump] Set Timeout to 10: %r\n", Status));
  }

  GetTimeoutVar();

  return EFI_SUCCESS;
}
