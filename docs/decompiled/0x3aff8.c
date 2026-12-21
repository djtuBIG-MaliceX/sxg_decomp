// sub_3AFF8 @ 0x3aff8 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3AFF8(int a1, __int16 a2)
{
  if ( ((*(_BYTE *)(a1 + 1) >> a2) & 1) != 0 )
    return 78 * a2 + a1 + 2;
  else
    return 0;
}

