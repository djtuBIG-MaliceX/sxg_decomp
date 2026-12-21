// sub_3D8CC @ 0x3d8cc size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_3D8CC@<ax>(int a1@<eax>)
{
  if ( byte_CF1E0 != 0 )
    return 0;
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  *(_DWORD *)(a1 + 280) = a1 + 330;
  return 1;
}

