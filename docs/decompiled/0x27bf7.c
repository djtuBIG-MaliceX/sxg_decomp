// sub_27BF7 @ 0x27bf7 size 0xbf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_27BF7(PCSZ SourceString)
{
  int result; // eax
  BOOLEAN v2; // bl
  signed int v3; // edi
  UNICODE_STRING String2; // [esp+0h] [ebp-10h] BYREF
  int v5; // [esp+8h] [ebp-8h] BYREF
  PVOID P; // [esp+Ch] [ebp-4h] BYREF

  sub_27FEF(&String2, SourceString);
  result = sub_28093(String2.Buffer, (int)&P, (int)&v5);
  if ( result >= 0 )
  {
    if ( String1.Buffer != nullptr )
    {
      v2 = RtlEqualUnicodeString(&String1, &String2, 1u);
      RtlFreeUnicodeString(&String2);
      if ( v2 != 0 )
      {
        ExFreePool(P);
        return 0;
      }
      sub_27BBE();
    }
    else
    {
      RtlFreeUnicodeString(&String2);
    }
    v3 = sub_27B54(P);
    if ( v3 < 0 )
    {
      ExFreePool(P);
      return v3 == -1073741670 ? 7 : 1;
    }
    sub_15EE8(17, (_BYTE *)0x14, (int)P);
    dword_CEAA4 = P;
    sub_27FEF(&String1, SourceString);
    return 0;
  }
  return result;
}

