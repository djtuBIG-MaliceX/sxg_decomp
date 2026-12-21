// sub_28014 @ 0x28014 size 0x7f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_28014(PCWSTR SourceString, PUNICODE_STRING Destination)
{
  USHORT v2; // di
  WCHAR *PoolWithTag; // eax
  _BYTE Src[44]; // [esp+8h] [ebp-34h] BYREF
  struct _UNICODE_STRING DestinationString; // [esp+34h] [ebp-8h] BYREF

  qmemcpy(Src, L"\\SystemRoot\\system32\\", sizeof(Src));
  RtlInitUnicodeString(&DestinationString, SourceString);
  v2 = DestinationString.MaximumLength + 44;
  PoolWithTag = (WCHAR *)ExAllocatePoolWithTag(
                           PagedPool,
                           ((unsigned __int16)(DestinationString.MaximumLength + 44) + 4095) & 0x1F000,
                           0x206D6457u);
  if ( PoolWithTag == nullptr )
    return -1073741670;
  Destination->Buffer = PoolWithTag;
  Destination->Length = 42;
  Destination->MaximumLength = v2;
  memmove(PoolWithTag, Src, 0x2Cu);
  RtlAppendUnicodeStringToString(Destination, &DestinationString);
  return 0;
}

