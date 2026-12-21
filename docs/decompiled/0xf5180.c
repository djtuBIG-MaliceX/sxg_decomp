// DriverEntry @ 0xf5180 size 0x38
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __stdcall DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
  NTSTATUS result; // eax
  int (*DriverUnload)(void); // ecx

  result = PcInitializeAdapterDriver(DriverObject, RegistryPath, AddDevice);
  dword_57340 = (int (*)(void))DriverObject->MajorFunction[14];
  DriverUnload = (int (*)(void))DriverObject->DriverUnload;
  DriverObject->MajorFunction[14] = (PDRIVER_DISPATCH)sub_1042C;
  DriverObject->DriverUnload = (PDRIVER_UNLOAD)sub_10480;
  dword_57344 = DriverUnload;
  return result;
}

