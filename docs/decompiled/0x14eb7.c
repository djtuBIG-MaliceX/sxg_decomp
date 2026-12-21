// sub_14EB7 @ 0x14eb7 size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_14EB7@<eax>(int a1@<esi>, PCWSTR SourceString, char a3)
{
  struct _UNICODE_STRING DestinationString; // [esp+0h] [ebp-8h] BYREF

  RtlInitUnicodeString(&DestinationString, SourceString);
  return (*(int (__stdcall **)(int, struct _UNICODE_STRING *, int, char *, int))(*(_DWORD *)a1 + 28))(
           a1,
           &DestinationString,
           4,
           &a3,
           4);
}

