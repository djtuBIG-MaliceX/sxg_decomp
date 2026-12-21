// sub_15959 @ 0x15959 size 0x7d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_15959@<eax>(_BYTE *a1@<eax>)
{
  LARGE_INTEGER v2; // rax
  LARGE_INTEGER v3; // rax
  LONGLONG v4; // kr08_8
  bool v5; // cc
  union _LARGE_INTEGER v7; // [esp+4h] [ebp-10h] BYREF
  union _LARGE_INTEGER Time; // [esp+Ch] [ebp-8h] BYREF

  if ( (a1[44] & 0x10) != 0 )
  {
    sub_2826E(&Time);
    sub_282AF(
      &v7,
      (unsigned __int8)a1[68] + 100 * (unsigned __int8)a1[60],
      (unsigned __int8)a1[76],
      (unsigned __int8)a1[84]);
    v2 = RtlExtendedIntegerMultiply((LARGE_INTEGER)1LL, 10000000);
    v3 = RtlExtendedIntegerMultiply(v2, 86400);
    v4 = v3.QuadPart + v7.QuadPart;
    v5 = Time.HighPart <= (int)((unsigned __int64)(v3.QuadPart + v7.QuadPart) >> 32);
    if ( Time.HighPart == (unsigned __int64)(v3.QuadPart + v7.QuadPart) >> 32 )
    {
      if ( Time.LowPart > (unsigned int)v4 )
        return 0;
      v5 = Time.HighPart <= SHIDWORD(v4);
    }
    if ( !v5 )
      return 0;
  }
  return 1;
}

