// sub_3C187 @ 0x3c187 size 0x5a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_3C187(int a1, int a2, int a3, char a4)
{
  int v4; // eax
  int v5; // ecx
  int result; // eax
  int v7; // eax
  unsigned __int8 v8; // [esp+Ch] [ebp+Ch]

  HIWORD(v4) = HIWORD(a3);
  LOWORD(a1) = *(unsigned __int8 *)(a3 + 26);
  v5 = a1 - 64;
  if ( (__int16)v5 > 0 )
  {
    v8 = a4 + 33;
    v7 = (__int16)v5;
    LOWORD(v7) = (unsigned __int8)byte_511A0[(__int16)v5];
    if ( (unsigned __int8)v7 >= v8 )
      LOWORD(v7) = v8;
    result = 2 * v7;
  }
  else
  {
    LOWORD(v4) = (unsigned __int8)(2 * a4);
    if ( (unsigned __int8)(2 * a4) < 0x5Eu )
    {
      v4 -= v5;
      if ( (__int16)v4 > 94 )
        v4 = 94;
    }
    result = v4 + 33;
  }
  if ( (__int16)result < 4 )
    return 4;
  return result;
}

