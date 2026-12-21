// sub_334CA @ 0x334ca size 0x7c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_334CA()
{
  _BYTE *v0; // esi
  int i; // edi
  _BYTE *v2; // esi
  int j; // edi
  int result; // eax

  v0 = &unk_D3B06;
  for ( i = 512; i != 0; --i )
  {
    sub_37C16(v0 - 134);
    *(v0 - 8) = -1;
    *(v0 - 9) = -1;
    *((_WORD *)v0 - 2) = -1;
    v0[1] = 0;
    *v0 = 0;
    *(v0 - 6) = 0;
    *(v0 - 7) = 0;
    *(v0 - 127) = 0;
    *(v0 - 126) = 0;
    *(_DWORD *)(v0 - 94) = 0;
    v0 += 148;
  }
  sub_390D0();
  v2 = &unk_CF335;
  for ( j = 64; j != 0; --j )
  {
    v2[5] = 0;
    *v2 = 0;
    *(_WORD *)(v2 - 15) = 0;
    *(_WORD *)(v2 - 17) = 0;
    *(v2 - 10) = 60;
    result = sub_394A5(v2 - 213);
    v2 += 288;
  }
  return result;
}

