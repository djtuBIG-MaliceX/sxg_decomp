// sub_3D92F @ 0x3d92f size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3D92F(int a1)
{
  if ( byte_CF1E0 != 0 )
    return 0;
  sub_3D8F9((_BYTE *)a1);
  *(_BYTE *)(a1 + 309) -= *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  *(_DWORD *)(a1 + 280) = (char *)&unk_CF29A + 288 * *(unsigned __int8 *)(a1 + 320);
  return 1;
}

