// sub_3F43B @ 0x3f43b size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_3F43B()
{
  int v0; // edx
  unsigned __int8 *v1; // ecx
  __int16 *v2; // eax
  __int16 v3; // di
  int v4; // esi

  v0 = 23;
  v1 = byte_51644;
  v2 = (__int16 *)&unk_54064;
  do
  {
    v3 = *v2;
    v4 = *v1;
    ++v2;
    ++v1;
    --v0;
    word_F4680[v4] = v3;
  }
  while ( v0 != 0 );
  return sub_3F37D(3u);
}

