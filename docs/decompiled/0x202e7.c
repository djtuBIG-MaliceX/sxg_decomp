// sub_202E7 @ 0x202e7 size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_202E7()
{
  int result; // eax

  if ( dword_CBB98 != 0 )
  {
    sub_27F17(dword_CBB98);
    dword_CBB98 = 0;
  }
  if ( dword_CBB9C != 0 )
  {
    sub_27F17(dword_CBB9C);
    dword_CBB9C = 0;
  }
  result = dword_CBBA0;
  if ( dword_CBBA0 != 0 )
  {
    result = sub_27F17(dword_CBBA0);
    dword_CBBA0 = 0;
  }
  return result;
}

