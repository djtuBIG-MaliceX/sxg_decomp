// sub_39D8F @ 0x39d8f size 0x4e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39D8F(unsigned __int8 a1, int a2)
{
  int result; // eax
  unsigned __int16 v3; // cx
  unsigned int v4; // ecx

  result = a2;
  *(_BYTE *)(a2 + 182) |= 2u;
  *(_BYTE *)(a2 + 189) = 0;
  *(_BYTE *)(a2 + 181) = 0;
  *(_BYTE *)(a2 + 188) = a1;
  *(_BYTE *)(a2 + 180) = a1;
  v3 = a1 << 7;
  *(_WORD *)(a2 + 190) = v3;
  v4 = (5 * (unsigned int)v3) >> 5;
  if ( v4 > 0x7F )
    LOBYTE(v4) = 127;
  *(_BYTE *)(a2 + 32) = v4;
  return result;
}

