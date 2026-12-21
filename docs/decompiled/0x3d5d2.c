// sub_3D5D2 @ 0x3d5d2 size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_BYTE *__stdcall sub_3D5D2(int a1)
{
  _BYTE *result; // eax

  result = (_BYTE *)(a1 + 256);
  if ( *(_BYTE *)(a1 + 256) >= 0x40u )
    *result = 127;
  return result;
}

