// sub_21221 @ 0x21221 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __fastcall sub_21221(__int16 a1, int a2, char a3)
{
  unsigned int v3; // ecx
  unsigned int result; // eax
  int v5; // eax

  v3 = a1 & 0x3FF;
  if ( a3 == 3 )
    return (unsigned __int16)v3;
  if ( a3 == 2 )
  {
    v5 = (v3 >> 7) & 7;
    if ( (_WORD)v5 == 7 )
      LOWORD(v5) = 15;
    return v3 & 0x7F | ((unsigned __int16)(15 - v5) << 16);
  }
  else
  {
    result = (unsigned __int16)v3;
    if ( (unsigned __int16)v3 > 0x200u )
      result = v3 | 0xFFFFFC00;
    if ( a3 == 1 )
      result *= 4;
  }
  return result;
}

