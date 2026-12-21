// sub_343F2 @ 0x343f2 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_343F2(int a1)
{
  __int16 result; // ax

  if ( (*(_BYTE *)(a1 + 278) & 8) == 0 )
    return *(_WORD *)(a1 + 274);
  result = sub_3736A(a1);
  *(_BYTE *)(a1 + 278) &= ~8u;
  *(_WORD *)(a1 + 274) = result;
  return result;
}

