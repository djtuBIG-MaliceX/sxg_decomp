// sub_27FEF @ 0x27fef size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
NTSTATUS __stdcall sub_27FEF(PUNICODE_STRING a1, PCSZ SourceString)
{
  struct _STRING DestinationString; // [esp+0h] [ebp-8h] BYREF

  RtlInitAnsiString(&DestinationString, SourceString);
  return RtlAnsiStringToUnicodeString(a1, &DestinationString, 1u);
}

