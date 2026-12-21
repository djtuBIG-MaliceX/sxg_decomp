// sub_345DA @ 0x345da size 0x82
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_345DA(__int16 a1, char a2)
{
  int v2; // esi
  int v3; // ecx
  int v5; // [esp-4h] [ebp-8h]

  if ( a1 < 0 )
  {
    v2 = a1 / 1200;
    v3 = -a1 % 1200;
  }
  else
  {
    v2 = a1 / 1200 + 1;
    v3 = 1200 - a1 % 1200;
  }
  LOWORD(v3) = word_4E470[(__int16)v3];
  if ( (__int16)v2 >= -8 )
  {
    if ( (a2 & 0xC0) == 0xC0 )
    {
      if ( (__int16)v2 <= 3 )
        return v3 | (v2 << 12);
      v5 = 3;
    }
    else
    {
      if ( (__int16)v2 <= 7 )
        return v3 | (v2 << 12);
      v5 = 7;
    }
    v2 = v5;
    return v3 | (v2 << 12);
  }
  do
  {
    ++v2;
    v3 = (__int16)v3 / 2;
  }
  while ( (_WORD)v2 != 0xFFF8 );
  return v3 | (v2 << 12);
}

