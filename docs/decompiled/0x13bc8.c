// PcRegisterSubdevice @ 0x13bc8 size 0x6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
NTSTATUS __stdcall PcRegisterSubdevice(PDEVICE_OBJECT DeviceObject, PWSTR Name, PUNKNOWN Unknown)
{
  return __imp_PcRegisterSubdevice(DeviceObject, Name, Unknown);
}

