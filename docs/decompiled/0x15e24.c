// PcNewRegistryKey @ 0x15e24 size 0x6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
NTSTATUS __stdcall PcNewRegistryKey(
        PREGISTRYKEY *OutRegistryKey,
        PUNKNOWN OuterUnknown,
        ULONG RegistryKeyType,
        ACCESS_MASK DesiredAccess,
        PVOID DeviceObject,
        PVOID SubDevice,
        POBJECT_ATTRIBUTES ObjectAttributes,
        ULONG CreateOptions,
        PULONG Disposition)
{
  return __imp_PcNewRegistryKey(
           OutRegistryKey,
           OuterUnknown,
           RegistryKeyType,
           DesiredAccess,
           DeviceObject,
           SubDevice,
           ObjectAttributes,
           CreateOptions,
           Disposition);
}

