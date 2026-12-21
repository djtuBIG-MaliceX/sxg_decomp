// sub_2032A @ 0x2032a size 0x65
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_2032A()
{
  if ( dword_CBB98 != 0 || dword_CBB9C != 0 || dword_CBBA0 != 0 )
    sub_202E7();
  dword_CBB98 = sub_27EF4(0x20000);
  if ( dword_CBB98 != 0 )
  {
    dword_CBB9C = sub_27EF4(0x8000);
    if ( dword_CBB9C != 0 )
    {
      dword_CBBA0 = sub_27EF4(0x20000);
      if ( dword_CBBA0 != 0 )
        return 0;
    }
  }
  sub_202E7();
  return -1;
}

