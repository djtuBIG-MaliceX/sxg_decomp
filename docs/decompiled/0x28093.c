// sub_28093 @ 0x28093 size 0x12c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __stdcall sub_28093(WCHAR *FileHandle, _DWORD *a2, ULONG *a3)
{
  NTSTATUS result; // eax
  NTSTATUS v4; // eax
  int v5; // esi
  PVOID PoolWithTag; // edi
  ULONG v7; // ecx
  _BYTE FileInformation[8]; // [esp+4h] [ebp-48h] BYREF
  ULONG v9; // [esp+Ch] [ebp-40h]
  struct _OBJECT_ATTRIBUTES ObjectAttributes; // [esp+1Ch] [ebp-30h] BYREF
  struct _UNICODE_STRING Destination; // [esp+34h] [ebp-18h] BYREF
  struct _IO_STATUS_BLOCK IoStatusBlock; // [esp+3Ch] [ebp-10h] BYREF
  ULONG Length; // [esp+44h] [ebp-8h]
  NTSTATUS v14; // [esp+48h] [ebp-4h]

  result = sub_28014(FileHandle, &Destination);
  if ( result >= 0 )
  {
    ObjectAttributes.ObjectName = &Destination;
    ObjectAttributes.Length = 24;
    ObjectAttributes.RootDirectory = nullptr;
    ObjectAttributes.Attributes = 64;
    ObjectAttributes.SecurityDescriptor = nullptr;
    ObjectAttributes.SecurityQualityOfService = nullptr;
    v14 = ZwCreateFile(
            (PHANDLE)&FileHandle,
            0x100001u,
            &ObjectAttributes,
            &IoStatusBlock,
            nullptr,
            0x80u,
            1u,
            1u,
            0x60u,
            nullptr,
            0);
    ExFreePool(Destination.Buffer);
    result = v14;
    if ( v14 >= 0 )
    {
      v4 = ZwQueryInformationFile(FileHandle, &IoStatusBlock, FileInformation, 0x18u, FileStandardInformation);
      if ( v4 < 0 )
      {
        v5 = v4;
LABEL_9:
        ZwClose(FileHandle);
        return v5;
      }
      Length = v9;
      if ( v9 == 0 )
      {
        v5 = -1073741823;
        goto LABEL_9;
      }
      PoolWithTag = ExAllocatePoolWithTag(PagedPool, (v9 + 4095) & 0xFFFFF000, 0x206D6457u);
      if ( PoolWithTag == nullptr )
      {
        v5 = -1073741670;
        goto LABEL_9;
      }
      v14 = ZwReadFile(FileHandle, nullptr, nullptr, nullptr, &IoStatusBlock, PoolWithTag, Length, nullptr, nullptr);
      ZwClose(FileHandle);
      if ( v14 < 0 )
      {
        v5 = v14;
LABEL_15:
        ExFreePool(PoolWithTag);
        return v5;
      }
      v7 = Length;
      if ( IoStatusBlock.Information != Length )
      {
        v5 = -1073741823;
        goto LABEL_15;
      }
      *a2 = PoolWithTag;
      if ( a3 != nullptr )
        *a3 = v7;
      return 0;
    }
  }
  return result;
}

