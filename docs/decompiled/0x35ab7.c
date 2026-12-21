// sub_35AB7 @ 0x35ab7 size 0x9e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_35AB7(int a1, __int16 a2, __int16 a3)
{
  int result; // eax
  char v4; // bl
  char v5; // dl
  unsigned __int8 v6; // cl
  int v7; // ecx
  unsigned __int16 v8; // cx

  result = a1;
  v4 = *(_BYTE *)(a1 + 81);
  v5 = v4;
  if ( v4 == -16 )
  {
    byte_F45B6 = 127;
    *(_WORD *)(a1 + 32) = a3;
    *(_BYTE *)(a1 + 82) = 127;
    *(_WORD *)(a1 + 30) = a2;
  }
  else
  {
    if ( a2 != *(_WORD *)(a1 + 30) )
    {
      *(_WORD *)(a1 + 30) = a2;
      v5 = 0x80;
    }
    if ( (unsigned __int8)v5 >= 0xC0u )
    {
      v7 = (unsigned __int16)(a3 - *(_WORD *)(a1 + 32));
      if ( (v7 & 0x8000u) != 0 )
        v7 = -v7;
      v8 = (unsigned __int16)v7 >> 1;
      if ( v8 >= 0x80u )
        v6 = 96;
      else
        v6 = byte_4F018[(__int16)v8];
      if ( (unsigned __int8)v5 >= 0xC1u )
      {
        if ( v6 < *(_BYTE *)(a1 + 82) )
          v6 = *(_BYTE *)(a1 + 82);
        *(_BYTE *)(a1 + 81) = v4 - 1;
      }
    }
    else
    {
      *(_BYTE *)(a1 + 81) = v5 + 1;
      v6 = 65;
    }
    *(_BYTE *)(a1 + 82) = v6;
    byte_F45B6 = v6;
    *(_WORD *)(a1 + 32) = a3;
  }
  return result;
}

