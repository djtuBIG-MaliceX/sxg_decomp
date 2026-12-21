// sub_3F468 @ 0x3f468 size 0xac
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F468(unsigned __int8 a1, unsigned __int8 a2, unsigned __int8 a3)
{
  int result; // eax
  int v4; // ecx
  int v5; // eax
  unsigned __int8 v6; // al
  int v7; // eax

  result = sub_30EAA(a3 | ((a2 | (a1 << 8)) << 8));
  if ( result == 0 )
  {
    v4 = dword_F34BC;
    if ( byte_CF1E0 == 0 )
    {
      v6 = *(_BYTE *)(a1 + dword_F34A8);
      if ( v6 == 0xFF )
        v6 = 0;
      else
        v4 = dword_F34B8;
      goto LABEL_12;
    }
    if ( byte_CF1E0 == 1 )
    {
      if ( a1 == 121 )
      {
        v5 = dword_F34B4;
      }
      else
      {
        v6 = *(_BYTE *)(a1 + dword_F34AC);
        if ( v6 != 1 )
          goto LABEL_12;
        v5 = dword_F34B0;
      }
      v6 = *(_BYTE *)(a2 + v5);
    }
    else
    {
      v6 = 0;
    }
LABEL_12:
    v7 = *(unsigned __int16 *)(v4 + 2 * (a3 + (v6 << 7)));
    if ( (unsigned __int16)v7 > 0x8000u )
      return dword_F34C4 + (unsigned __int16)&_ImageBase[v7];
    else
      return dword_F34C0 + (unsigned __int16)(2 * v7);
  }
  return result;
}

