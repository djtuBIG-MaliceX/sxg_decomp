// sub_1789E @ 0x1789e size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned int __stdcall sub_1789E(int a1)
{
  unsigned int result; // eax
  int v2; // ecx
  unsigned int v3; // eax

  if ( dword_573A0 != 0 )
    return 0;
  if ( a1 != 0 )
  {
    dword_5745C = sub_27CF1();
    result = 0;
  }
  else
  {
    v2 = sub_27CF1();
    v3 = (v2 - dword_5745C) / 0x64u;
    if ( v3 != 0 )
      result = dword_573B0 / v3;
    else
      result = 0;
    dword_5745C = v2;
  }
  dword_573B0 = 0;
  return result;
}

