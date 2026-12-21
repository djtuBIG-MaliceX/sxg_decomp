// sub_34200 @ 0x34200 size 0x8f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_34200()
{
  char *v0; // esi
  int i; // edi
  int v2; // edx
  _BYTE *v3; // eax

  v0 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    sub_3ADC9(v0);
    v0 += 288;
  }
  v2 = 0;
  v3 = &unk_D3B0C;
  do
  {
    *(v3 - 15) = -1;
    *(v3 - 14) = -1;
    *((_WORD *)v3 - 5) = -1;
    *((_WORD *)v3 - 70) = v2;
    v3[2] = 0;
    *v3 = 0;
    *(v3 - 1) = 0;
    *(v3 - 5) = 0;
    *(v3 - 6) = 0;
    *(v3 - 7) = 0;
    *(v3 - 132) = 0;
    *(v3 - 133) = 0;
    *(v3 - 8) = 0;
    *(v3 - 12) = 0;
    *(v3 - 13) = 0;
    *(v3 - 135) = 0;
    *(v3 - 2) = 60;
    *(v3 - 3) = 60;
    *(v3 - 138) = 0;
    *((_WORD *)v3 - 62) = 0;
    *((_WORD *)v3 - 63) = 0;
    *((_DWORD *)v3 - 25) = 0;
    v3 += 148;
    ++v2;
  }
  while ( (__int16)v2 < 512 );
  return sub_390D0(0);
}

