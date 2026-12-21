// sub_1229C @ 0x1229c size 0xb6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1229C(WCHAR *SourceString, PCWSTR a2, _DWORD *a3)
{
  int v3; // edi
  _DWORD *PoolWithTag; // eax
  _DWORD *v6; // esi
  struct _OBJECT_ATTRIBUTES ObjectAttributes; // [esp+8h] [ebp-2Ch] BYREF
  struct _UNICODE_STRING ValueName; // [esp+20h] [ebp-14h] BYREF
  struct _UNICODE_STRING DestinationString; // [esp+28h] [ebp-Ch] BYREF
  ULONG ResultLength; // [esp+30h] [ebp-4h] BYREF

  v3 = 0;
  RtlInitUnicodeString(&DestinationString, SourceString);
  RtlInitUnicodeString(&ValueName, a2);
  ObjectAttributes.ObjectName = &DestinationString;
  ObjectAttributes.Length = 24;
  ObjectAttributes.RootDirectory = nullptr;
  memset(&ObjectAttributes.Attributes, 0, 12);
  if ( ZwOpenKey((PHANDLE)&SourceString, 1u, &ObjectAttributes) != 0 )
    return 0;
  ResultLength = 20;
  PoolWithTag = ExAllocatePoolWithTag(PagedPool, 0x14u, 0x49536D44u);
  v6 = PoolWithTag;
  if ( PoolWithTag != nullptr )
  {
    if ( ZwQueryValueKey(SourceString, &ValueName, KeyValuePartialInformation, PoolWithTag, 4u, &ResultLength) == 0
      && v6[1] == 4
      && v6[2] == 4 )
    {
      *a3 = v6[3];
      v3 = 1;
    }
    ExFreePool(v6);
  }
  ZwClose(SourceString);
  return v3;
}

