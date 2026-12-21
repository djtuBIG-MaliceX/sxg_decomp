// sub_37B39 @ 0x37b39 size 0x3d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_37B39@<ax>(int a1@<esi>)
{
  bool v1; // zf
  __int16 result; // ax

  *(_BYTE *)(a1 + 115) = *(_BYTE *)(a1 + 114);
  v1 = *(_WORD *)(a1 + 16) == 0;
  *(_BYTE *)(a1 + 113) = 0;
  if ( v1 )
  {
    *(_BYTE *)(a1 + 124) &= ~1u;
    result = sub_3571E(*(_WORD *)a1, *(_BYTE *)(a1 + 110));
    *(_BYTE *)(a1 + 2) = 1;
  }
  else
  {
    *(_WORD *)(a1 + 16) = 0;
    result = sub_32D43(*(_WORD *)a1);
    *(_BYTE *)(a1 + 2) = 6;
  }
  return result;
}

