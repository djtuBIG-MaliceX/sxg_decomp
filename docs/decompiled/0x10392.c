// StartDevice @ 0x10392 size 0x99
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __userpurge StartDevice@<eax>(int a1@<esi>, PDEVICE_OBJECT DeviceObject, PIRP Irp, PRESOURCELIST ResourceList)
{
  NTSTATUS result; // eax
  NTSTATUS v5; // esi
  PPORT v6; // eax
  struct IPortVtbl *lpVtbl; // ecx
  int v9; // [esp+0h] [ebp-8h] BYREF
  PPORT OutPort; // [esp+4h] [ebp-4h] BYREF

  if ( ResourceList == nullptr )
    return -1073741811;
  result = PcNewPort(&OutPort, &ClassID);
  if ( result >= 0 )
  {
    v5 = sub_13556((int)&v9, 0, NonPagedPool);
    v6 = OutPort;
    lpVtbl = OutPort->lpVtbl;
    if ( v5 >= 0 )
    {
      v5 = ((int (__stdcall *)(PPORT, PDEVICE_OBJECT, PIRP, int, _DWORD, PRESOURCELIST, int))lpVtbl->Init)(
             OutPort,
             DeviceObject,
             Irp,
             v9,
             0,
             ResourceList,
             a1);
      if ( v5 >= 0 )
      {
        v5 = PcRegisterSubdevice(DeviceObject, (PWSTR)L"SXGXGWDM", (PUNKNOWN)OutPort);
        sub_15071(DeviceObject);
        (*(void (__cdecl **)(int))(*(_DWORD *)v9 + 8))(v9);
        v6 = OutPort;
      }
      else
      {
        ((void (__cdecl *)(PPORT))OutPort->lpVtbl->Release)(OutPort);
        v6 = (PPORT)v9;
      }
      lpVtbl = v6->lpVtbl;
    }
    lpVtbl->Release((IKsTopology *)v6);
    return v5;
  }
  return result;
}

