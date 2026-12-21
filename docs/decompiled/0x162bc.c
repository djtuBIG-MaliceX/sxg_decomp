// sub_162BC @ 0x162bc size 0x3d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int (__stdcall *__stdcall sub_162BC(int a1))(int)
{
  if ( dword_57238 == 1 )
  {
    if ( a1 != 0 )
      return sub_1893D;
    else
      return sub_188FE;
  }
  else if ( dword_57238 == 2 )
  {
    if ( a1 != 0 )
      return sub_1918E;
    else
      return sub_19144;
  }
  else
  {
    return (int (__stdcall *)(int))a1;
  }
}

