// sub_3D615 @ 0x3d615 size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3D615(int a1)
{
  int result; // eax

  if ( byte_CF243 != 0 )
  {
    result = a1;
    if ( *(_BYTE *)(a1 + 330) == 0 )
    {
      nullsub_8();
      sub_39A94();
      return sub_2FB29();
    }
  }
  return result;
}

