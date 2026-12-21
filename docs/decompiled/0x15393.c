// sub_15393 @ 0x15393 size 0xb4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __userpurge sub_15393@<eax>(int a1@<esi>, PCSZ SourceString, char a3)
{
  NTSTATUS v3; // ebx
  struct _UNICODE_STRING DestinationString; // [esp+8h] [ebp-1Ch] BYREF
  struct _UNICODE_STRING UnicodeString; // [esp+10h] [ebp-14h] BYREF
  _BYTE v7[4]; // [esp+18h] [ebp-Ch] BYREF
  PREGISTRYKEY OutRegistryKey; // [esp+1Ch] [ebp-8h] BYREF
  int v9; // [esp+20h] [ebp-4h] BYREF

  v3 = -1073741823;
  if ( DeviceObject != nullptr )
  {
    v3 = PcNewRegistryKey(
           &OutRegistryKey,
           nullptr,
           2u,
           (ACCESS_MASK)&unk_F003F,
           DeviceObject,
           nullptr,
           nullptr,
           0,
           nullptr);
    if ( v3 >= 0 )
    {
      RtlInitUnicodeString(&DestinationString, L"sxgsetup");
      v3 = ((int (__stdcall *)(PREGISTRYKEY, int *, _DWORD, void *, struct _UNICODE_STRING *, _DWORD, _BYTE *, int))OutRegistryKey->lpVtbl->NewSubKey)(
             OutRegistryKey,
             &v9,
             0,
             &unk_F003F,
             &DestinationString,
             0,
             v7,
             a1);
      if ( v3 >= 0 )
      {
        sub_27FEF(&UnicodeString, SourceString);
        sub_14EB7(v9, UnicodeString.Buffer, a3);
        RtlFreeUnicodeString(&UnicodeString);
        sub_14F37(&a3, 0, SourceString, nullptr);
        (*(void (__stdcall **)(int))(*(_DWORD *)v9 + 8))(v9);
      }
      ((void (__cdecl *)(PREGISTRYKEY))OutRegistryKey->lpVtbl->Release)(OutRegistryKey);
    }
  }
  return v3;
}

