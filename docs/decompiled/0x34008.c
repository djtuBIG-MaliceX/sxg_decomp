// sub_34008 @ 0x34008 size 0x82
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_34008(unsigned __int8 a1, _BYTE *a2)
{
  _BYTE *result; // eax
  char v3; // dl
  _BYTE *v4; // edx
  char v5; // bl
  char v6; // dl
  char v7; // cl

  result = a2;
  v3 = a2[47];
  a2[176] &= ~4u;
  if ( v3 != 0 )
  {
    if ( a1 == 127 )
    {
      v7 = a2[179];
      if ( (v7 & 2) != 0 && a2[177] == 127 )
      {
        if ( v3 == 1 )
          return sub_33D50(a2);
      }
      else
      {
        a2[179] = v7 | 1;
        a2[178] = 127;
      }
    }
    else
    {
      v4 = a2 + 179;
      v5 = a2[179];
      if ( (v5 & 2) != 0 )
      {
        a2[182] &= 0xFCu;
        *v4 = v5 | 4;
      }
      *v4 |= 1u;
      v6 = a2[177];
      a2[178] = a1;
      return sub_33D07(a2, a1, v6);
    }
  }
  return result;
}

