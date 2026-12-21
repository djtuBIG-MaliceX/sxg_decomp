// sub_32BC0 @ 0x32bc0 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_32BC0()
{
  int v0; // edi
  _BYTE *v1; // esi
  int result; // eax

  v0 = 0;
  v1 = &unk_D3AFC;
  do
  {
    if ( *(v1 - 122) != 0 && *(v1 - 121) == 1 )
    {
      *v1 &= ~1u;
      result = sub_3571E(v0, *(v1 - 17));
    }
    v1 += 148;
    ++v0;
  }
  while ( (__int16)v0 < 512 );
  return result;
}

