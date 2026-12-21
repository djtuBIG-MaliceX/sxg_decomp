// PcAddAdapterDevice @ 0x13bd4 size 0x6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
NTSTATUS __stdcall PcAddAdapterDevice(
        PDRIVER_OBJECT DriverObject,
        PDEVICE_OBJECT PhysicalDeviceObject,
        PCPFNSTARTDEVICE StartDevice,
        ULONG MaxObjects,
        ULONG DeviceExtensionSize)
{
  return __imp_PcAddAdapterDevice(DriverObject, PhysicalDeviceObject, StartDevice, MaxObjects, DeviceExtensionSize);
}

