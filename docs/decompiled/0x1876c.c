// sub_1876C @ 0x1876c size 0x192
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_1876C@<eax>(char a1@<efl>)
{
  unsigned int v1; // kr00_4
  unsigned int v2; // kr04_4
  unsigned int v3; // kr08_4
  unsigned int v4; // kr0C_4
  int result; // eax

  dword_C5598 = 0;
  dword_C559C = 0;
  dword_C55A0 = 0;
  dword_C55A4 = 0;
  dword_C55A8 = 0;
  dword_C55AC = 0;
  dword_C55B0 = 0;
  dword_C55B4 = 0;
  dword_C55B8 = 0;
  v1 = __readeflags();
  __writeeflags(((unsigned int)&loc_3FFFC + 4) ^ v1);
  v2 = __readeflags();
  if ( v1 == v2 )
    return 3;
  v3 = __readeflags();
  __writeeflags(v3 ^ 0x200000);
  v4 = __readeflags();
  if ( v3 == v4 )
  {
    if ( a1 != 2 )
      return 4;
    sub_186FD();
    return dword_C5598;
  }
  sub_185C9();
  if ( dword_C559C == dword_572F4 && dword_C55A0 == dword_572F8 && dword_C55A4 == dword_572FC )
  {
    result = dword_C5598 | 0x800;
    if ( dword_C55A8 == 6 && dword_C55B4 != 0 && (unsigned int)dword_C55B8 <= 0x41 )
      return dword_C5598 | 0x1800;
  }
  else
  {
    if ( dword_C559C != dword_5730C || dword_C55A0 != dword_57310 || dword_C55A4 != dword_57314 )
    {
      if ( dword_C559C == dword_57300 && dword_C55A0 == dword_57304 && dword_C55A4 == dword_57308 )
        return dword_C5598 | 0x400;
      return dword_C5598;
    }
    result = dword_C5598 | 0x400;
    if ( dword_C55A8 == 5 && (dword_C55AC == 6 || dword_C55AC == 7) )
      return dword_C5598 | 0x2400;
  }
  return result;
}

