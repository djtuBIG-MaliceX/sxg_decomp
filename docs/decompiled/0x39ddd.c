// sub_39DDD @ 0x39ddd size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_39DDD(unsigned __int8 a1, int a2)
{
  char v2; // dl
  unsigned __int16 v3; // ax
  unsigned int v4; // eax

  v2 = *(_BYTE *)(a2 + 182);
  if ( (v2 & 2) != 0 )
  {
    v3 = a1 + (*(unsigned __int8 *)(a2 + 188) << 7);
    *(_WORD *)(a2 + 190) = v3;
    v4 = (5 * (unsigned int)v3) >> 5;
    if ( v4 > 0x7F )
      LOBYTE(v4) = 127;
    *(_BYTE *)(a2 + 32) = v4;
  }
  *(_BYTE *)(a2 + 189) = a1;
  *(_BYTE *)(a2 + 181) = a1;
  *(_BYTE *)(a2 + 182) = v2 | 1;
}

