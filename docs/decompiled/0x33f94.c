// sub_33F94 @ 0x33f94 size 0x74
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_33F94(char a1, _BYTE *a2)
{
  _BYTE *result; // eax
  _BYTE *v3; // ecx
  char v4; // dl
  char v5; // cl

  result = a2;
  a2[179] &= ~4u;
  if ( a2[48] != 0 )
  {
    if ( a1 == 127 )
    {
      v5 = a2[176];
      if ( (v5 & 1) != 0 && a2[175] == 127 )
      {
        if ( a2[47] == 1 )
          return sub_33D50(a2);
      }
      else
      {
        a2[176] = v5 | 2;
        a2[174] = 127;
      }
    }
    else
    {
      v3 = a2 + 176;
      v4 = a2[176];
      if ( (v4 & 1) != 0 )
      {
        a2[182] &= 0xFCu;
        *v3 = v4 | 4;
      }
      *v3 |= 2u;
      a2[174] = a1;
    }
  }
  return result;
}

