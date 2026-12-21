// sub_14EDF @ 0x14edf size 0x44
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_14EDF(PCSZ a1, PCWSTR SourceString)
{
  int v2; // esi
  struct _UNICODE_STRING DestinationString; // [esp+4h] [ebp-10h] BYREF
  UNICODE_STRING String1; // [esp+Ch] [ebp-8h] BYREF

  sub_27FEF(&String1, a1);
  RtlInitUnicodeString(&DestinationString, SourceString);
  v2 = RtlEqualUnicodeString(&String1, &DestinationString, 1u);
  RtlFreeUnicodeString(&String1);
  return v2;
}

