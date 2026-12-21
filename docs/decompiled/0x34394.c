// sub_34394 @ 0x34394 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_34394(int a1)
{
  __int16 result; // ax

  if ( (*(_BYTE *)(a1 + 278) & 4) == 0 )
    return *(_WORD *)(a1 + 270);
  result = sub_37954(a1);
  *(_BYTE *)(a1 + 278) &= ~4u;
  *(_WORD *)(a1 + 270) = result;
  return result;
}

