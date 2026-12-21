// sub_159D6 @ 0x159d6 size 0xd1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_159D6@<eax>(int a1@<eax>)
{
  int v2; // edi
  LARGE_INTEGER v4; // rax
  LARGE_INTEGER v5; // rax
  LONGLONG v6; // rax
  bool v7; // cc
  struct _UNICODE_STRING UnicodeString; // [esp+4h] [ebp-1Ch] BYREF
  union _LARGE_INTEGER Time; // [esp+Ch] [ebp-14h] BYREF
  union _LARGE_INTEGER Buffer; // [esp+14h] [ebp-Ch] BYREF
  PVOID P; // [esp+1Ch] [ebp-4h] BYREF

  if ( (*(_BYTE *)(a1 + 44) & 0x10) != 0 )
  {
    sub_2826E(&Time);
    sub_27FEF(&UnicodeString, (PCSZ)(a1 + 24));
    Buffer = Time;
    sub_15D06(&Buffer, 8, 43);
    sub_281BF(UnicodeString.Buffer, &Buffer, 8u);
    v2 = sub_28093(UnicodeString.Buffer, (int)&P, 0);
    RtlFreeUnicodeString(&UnicodeString);
    if ( v2 < 0 )
      return 0;
    sub_15D06(P, 8, 43);
    Buffer = *(union _LARGE_INTEGER *)P;
    ExFreePool(P);
    v4 = RtlExtendedIntegerMultiply((LARGE_INTEGER)*(unsigned __int8 *)(a1 + 52), 10000000);
    v5 = RtlExtendedIntegerMultiply(v4, 86400);
    v6 = Buffer.QuadPart + v5.QuadPart;
    v7 = Time.HighPart <= SHIDWORD(v6);
    if ( Time.HighPart == HIDWORD(v6) )
    {
      if ( Time.LowPart > (unsigned int)v6 )
        return 0;
      v7 = Time.HighPart <= SHIDWORD(v6);
    }
    if ( !v7 )
      return 0;
  }
  return 1;
}

