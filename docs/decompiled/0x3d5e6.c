// sub_3D5E6 @ 0x3d5e6 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3D5E6(int a1)
{
  int result; // eax

  if ( byte_CF243 != 0 )
  {
    nullsub_8();
    if ( *(_BYTE *)(a1 + 313) == 3 )
    {
      return sub_39A19();
    }
    else
    {
      sub_399D3();
      return sub_2FB29();
    }
  }
  return result;
}

