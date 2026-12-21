// sub_32D72 @ 0x32d72 size 0x5d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void sub_32D72()
{
  unsigned __int16 v0; // si
  char *v1; // eax
  __int16 v2; // cx
  __int16 v3; // cx

  v0 = 0;
  while ( v0 < (unsigned __int16)word_F4530 )
  {
    v1 = (char *)&unk_D3A80 + 148 * word_CED60[v0];
    v2 = *((_WORD *)v1 + 8);
    if ( v2 <= 0 || (v3 = v2 - 20, *((_WORD *)v1 + 8) = v3, v3 > 0) )
    {
      ++v0;
    }
    else
    {
      v1[113] = 0;
      sub_37A2E(v1);
      sub_356C5();
      sub_32D17(v0);
    }
  }
}

