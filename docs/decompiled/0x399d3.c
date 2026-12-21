// sub_399D3 @ 0x399d3 size 0x46
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_399D3()
{
  char *v0; // eax
  int i; // ecx

  byte_F455D = 0;
  byte_CF1E0 = 1;
  dword_E8A04 = 1;
  sub_399BD(1);
  sub_39692();
  v0 = &byte_CF290;
  for ( i = 64; i != 0; --i )
  {
    *v0 = 0;
    v0 += 288;
  }
  sub_3410A();
  sub_332D5();
  sub_32DEB();
  return sub_37932();
}

