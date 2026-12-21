// sub_34421 @ 0x34421 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_34421(int a1)
{
  char result; // al

  if ( (*(_BYTE *)(a1 + 278) & 0x10) == 0 )
    return *(_BYTE *)(a1 + 276);
  result = sub_37520(a1);
  *(_BYTE *)(a1 + 278) &= ~0x10u;
  *(_BYTE *)(a1 + 276) = result;
  return result;
}

