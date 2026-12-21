// sub_39230 @ 0x39230 size 0x44
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_39230(int a1, int a2, char *a3)
{
  char *v3; // ecx
  int result; // eax
  int v5; // esi

  v3 = a3;
  result = 0;
  if ( a3[128] != 0 )
  {
    v5 = (unsigned __int8)a3[128];
    do
    {
      LOWORD(a2) = (unsigned __int8)v3[114];
      v3[142] = 1;
      if ( (__int16)a2 > (__int16)result )
        result = a2;
      v3 = (char *)&unk_D3A80 + 148 * *((__int16 *)v3 + 65);
      --v5;
    }
    while ( v5 != 0 );
  }
  return result;
}

