// sub_324E8 @ 0x324e8 size 0xb1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __usercall sub_324E8@<al>(unsigned __int16 *a1@<eax>)
{
  __int16 v2; // bx
  char v3; // al
  char v4; // al
  unsigned __int16 v5; // di
  char result; // al
  int v7; // esi

  if ( *((_BYTE *)a1 + 5) == 0 || a1[12] == a1[11] )
  {
    v2 = 0;
  }
  else
  {
    sub_36866(a1);
    v2 = 1;
  }
  v3 = *((_BYTE *)a1 + 6);
  if ( v3 != 3 && v3 != 5 )
  {
    sub_36825(a1);
    v2 = 1;
  }
  v4 = *((_BYTE *)a1 + 9);
  if ( v4 != 3 && v4 != 5 )
  {
    sub_36194(a1);
    v2 = 1;
  }
  v5 = a1[7] & 7;
  if ( (a1[7] & 7) != 0 )
  {
    result = sub_35E3E(a1, *((_DWORD *)a1 + 11));
  }
  else
  {
    result = *((_BYTE *)a1 + 10);
    byte_F45B0 = result;
  }
  if ( ((unsigned __int16)v2 | v5) != 0 )
  {
    a1[7] &= 0x39u;
    word_F45C4 = sub_346CE(a1);
    sub_35D9D(a1, (unsigned __int16)(a1[13] + a1[14]));
    v7 = *a1;
    sub_35789(v7, word_F45C4);
    return sub_35A75(v7);
  }
  return result;
}

