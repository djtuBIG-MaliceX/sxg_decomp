// sub_34365 @ 0x34365 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_34365(int a1)
{
  __int16 result; // ax

  if ( (*(_BYTE *)(a1 + 278) & 2) == 0 )
    return *(_WORD *)(a1 + 268);
  result = sub_344C2(a1);
  *(_BYTE *)(a1 + 278) &= ~2u;
  *(_WORD *)(a1 + 268) = result;
  return result;
}

