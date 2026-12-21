// sub_3C1E1 @ 0x3c1e1 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_3C1E1(int a1, int a2, int a3, unsigned __int8 a4)
{
  int v4; // eax
  int v5; // ecx
  int v6; // eax
  int result; // eax

  HIWORD(v4) = HIWORD(a3);
  LOWORD(a1) = *(unsigned __int8 *)(a3 + 26);
  v5 = a1 - 64;
  if ( (__int16)v5 > 0 )
  {
    v6 = (__int16)v5;
    LOWORD(v6) = (unsigned __int8)byte_511A0[(__int16)v5];
    if ( (unsigned __int8)v6 >= a4 )
      LOWORD(v6) = a4;
  }
  else
  {
    LOWORD(v4) = a4;
    LOWORD(v5) = (__int16)v5 >> 1;
    v6 = v4 - v5;
    if ( (__int16)v6 > 63 )
      v6 = 63;
  }
  if ( (_WORD)v6 == 0 )
    v6 = 4;
  result = 2 * v6;
  if ( (_WORD)result == 126 )
    return 255;
  return result;
}

