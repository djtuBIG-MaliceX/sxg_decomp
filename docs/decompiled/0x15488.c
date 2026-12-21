// sub_15488 @ 0x15488 size 0xec
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_15488()
{
  int v1; // eax
  int v2; // esi
  int v3; // eax
  const char *v4; // eax
  const char *v5; // eax

  if ( dword_57358 != 0 )
    return -2005397201;
  v1 = sub_15911();
  if ( v1 != 0 )
    return v1 != 7 ? -2147467259 : (int)&unk_6C009 - 2147467259;
  dword_57360 = (PCSZ)sub_27EF4(1792);
  if ( dword_57360 == nullptr )
  {
    v2 = -2147024882;
LABEL_10:
    sub_15911();
    return v2;
  }
  v3 = sub_15B50(2, nullptr, 0);
  if ( v3 != 0 )
  {
    if ( v3 != 4 )
    {
      sub_27F17(dword_57360);
      v2 = -2147467259;
      goto LABEL_10;
    }
  }
  else
  {
    v4 = (const char *)sub_15939();
    if ( sub_27BF7(v4) != 0 )
    {
      v5 = (const char *)sub_15953();
      if ( sub_27BF7(v5) != 0 )
      {
        sub_15B50(3, nullptr, 0);
        sub_27F17(dword_57360);
        sub_15911();
        return -2147467259;
      }
    }
    sub_15B50(17, (PCSZ)0x50, 0);
    sub_15B50(29, nullptr, 0);
    dword_57358 = 1;
    dword_56F10 = 0xFFFF;
    dword_5735C = 0;
  }
  return 0;
}

