// sub_3444E @ 0x3444e size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3444E(int a1)
{
  char result; // al

  if ( (*(_BYTE *)(a1 + 278) & 0x20) == 0 )
    return *(_BYTE *)(a1 + 277);
  result = sub_37448(a1);
  *(_BYTE *)(a1 + 278) &= ~0x20u;
  *(_BYTE *)(a1 + 277) = result;
  return result;
}

