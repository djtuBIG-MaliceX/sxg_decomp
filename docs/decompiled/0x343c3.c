// sub_343C3 @ 0x343c3 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_343C3(int a1)
{
  __int16 result; // ax

  if ( (*(_BYTE *)(a1 + 278) & 1) == 0 )
    return *(_WORD *)(a1 + 272);
  result = sub_35C45(a1);
  *(_BYTE *)(a1 + 278) &= ~1u;
  *(_WORD *)(a1 + 272) = result;
  return result;
}

