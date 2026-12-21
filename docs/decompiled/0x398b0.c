// sub_398B0 @ 0x398b0 size 0x10d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_398B0(char a1)
{
  int v1; // ecx
  _BYTE *v2; // eax
  char *v3; // esi
  char v4; // dl
  char *v5; // edi
  char *v6; // esi
  int result; // eax
  char *v8; // esi
  __int16 v9; // dx
  __int16 v10; // cx
  int i; // [esp+0h] [ebp-8h]
  int j; // [esp+0h] [ebp-8h]
  unsigned __int8 v13; // [esp+4h] [ebp-4h]
  char v14; // [esp+4h] [ebp-4h]

  if ( byte_CF1E0 != 0 )
    v13 = byte_CF1E0 == 1 && a1 == 1;
  else
    v13 = 2;
  if ( a1 != 2 )
  {
    if ( a1 == 3 )
      sub_39580();
    else
      sub_395B5();
  }
  if ( a1 != 2 )
  {
    byte_CF1DC = 127;
    byte_CF1DD = 0;
    byte_CF1DE = 64;
    sub_395C4();
  }
  sub_3AE3C();
  v1 = 0;
  v2 = &unk_CF33C;
  v3 = (char *)&unk_50288;
  do
  {
    v4 = *v3;
    v2[1] = v1;
    *v2 = v4;
    v2 += 288;
    ++v1;
    ++v3;
  }
  while ( (unsigned __int16)v1 < 0x40u );
  v5 = byte_CF260;
  v6 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    sub_3971D((int)v6, v13, a1);
    v6 += 288;
  }
  result = 16 * v13;
  v14 = 0;
  v8 = &byte_F5128;
  v9 = 512;
  for ( j = 64; j != 0; --j )
  {
    v10 = (unsigned __int8)byte_516F0[(v14 & 0xF) + result];
    if ( v10 > v9 )
    {
      *v8 = v9;
      *v5 = v9;
      v9 = 0;
    }
    else
    {
      *v8 = v10;
      *v5 = v10;
      v9 -= v10;
    }
    ++v8;
    v5 += 288;
    ++v14;
  }
  if ( a1 != 2 )
    return sub_396D6();
  return result;
}

