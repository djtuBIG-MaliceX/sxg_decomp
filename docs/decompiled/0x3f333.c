// sub_3F333 @ 0x3f333 size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F333(unsigned __int16 a1, unsigned __int16 a2)
{
  if ( a1 < 0x200u )
    return sub_31A11((_BYTE *)0x15, a2 + ((unsigned __int16)((a1 - 384) >> 1) << 16));
  else
    return sub_31A11((_BYTE *)0x14, a2 + ((unsigned __int16)((a1 - 512) >> 1) << 16));
}

