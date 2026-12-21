// PcInitializeAdapterDriver @ 0x13bda size 0x6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
NTSTATUS __stdcall PcInitializeAdapterDriver(
        PDRIVER_OBJECT DriverObject,
        PUNICODE_STRING RegistryPathName,
        PDRIVER_ADD_DEVICE AddDevice)
{
  return __imp_PcInitializeAdapterDriver(DriverObject, RegistryPathName, AddDevice);
}

