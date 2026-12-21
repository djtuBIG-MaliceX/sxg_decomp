// sub_3D830 @ 0x3d830 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_3D830@<ax>(int a1@<eax>, int a2)
{
  LOBYTE(a1) = a1 & 4;
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  *(_DWORD *)(a1 + 280) = &byte_CF170;
  return 1;
}

