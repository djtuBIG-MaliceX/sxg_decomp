// sub_3AFDB @ 0x3afdb size 0x12
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3AFDB(int a1)
{
  return ((*(_BYTE *)(a1 + 1) & 2) != 0) + 1;
}

