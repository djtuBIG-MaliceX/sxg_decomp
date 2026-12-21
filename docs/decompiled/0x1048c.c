// AddDevice @ 0x1048c size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __stdcall AddDevice(struct _DRIVER_OBJECT *DriverObject, struct _DEVICE_OBJECT *PhysicalDeviceObject)
{
  return PcAddAdapterDevice(DriverObject, PhysicalDeviceObject, (PCPFNSTARTDEVICE)StartDevice, 1u, 0);
}

