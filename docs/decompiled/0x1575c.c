// sub_1575C @ 0x1575c size 0x51
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_1575C()
{
  int result; // eax

  if ( dword_57358 != 0 )
  {
    if ( dword_5735C != 0 )
      sub_15725();
    sub_15B50(28, nullptr, 0);
    sub_15B50(17, (PCSZ)0x51, 0);
    sub_27BBE();
    sub_15B50(3, nullptr, 0);
    sub_27F17(dword_57360);
    result = sub_15911();
    dword_57358 = 0;
  }
  return result;
}

