// sub_281BF @ 0x281bf size 0xaf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_281BF(WCHAR *FileHandle, PVOID Buffer, ULONG Length)
{
  int result; // eax
  NTSTATUS v4; // edi
  struct _OBJECT_ATTRIBUTES ObjectAttributes; // [esp+4h] [ebp-28h] BYREF
  struct _IO_STATUS_BLOCK IoStatusBlock; // [esp+1Ch] [ebp-10h] BYREF
  struct _UNICODE_STRING Destination; // [esp+24h] [ebp-8h] BYREF

  result = sub_28014(FileHandle, &Destination);
  if ( result >= 0 )
  {
    ObjectAttributes.ObjectName = &Destination;
    ObjectAttributes.Length = 24;
    ObjectAttributes.RootDirectory = nullptr;
    ObjectAttributes.Attributes = 64;
    ObjectAttributes.SecurityDescriptor = nullptr;
    ObjectAttributes.SecurityQualityOfService = nullptr;
    v4 = ZwCreateFile(
           (PHANDLE)&FileHandle,
           0x100002u,
           &ObjectAttributes,
           &IoStatusBlock,
           nullptr,
           0x80u,
           2u,
           2u,
           0x60u,
           nullptr,
           0);
    ExFreePool(Destination.Buffer);
    if ( v4 < 0 )
      return v4;
    v4 = ZwWriteFile(FileHandle, nullptr, nullptr, nullptr, &IoStatusBlock, Buffer, Length, nullptr, nullptr);
    ZwClose(FileHandle);
    if ( v4 < 0 )
      return v4;
    else
      return Length != IoStatusBlock.Information ? 0xC0000001 : 0;
  }
  return result;
}

