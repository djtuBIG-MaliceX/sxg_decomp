// sub_34EBC @ 0x34ebc size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34EBC(int a1)
{
  *(_BYTE *)(a1 + 311) += *(_BYTE *)(a1 + 312);
  --*(_WORD *)(a1 + 294);
  return a1;
}

