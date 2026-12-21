// sub_3DA43 @ 0x3da43 size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_3DA43(int a1)
{
  __int16 v1; // dx
  char *result; // eax
  int v3; // esi
  unsigned __int8 *v4; // ecx
  char *v5; // ecx
  int i; // esi

  v1 = 0;
  result = (char *)(a1 + 330);
  v3 = 16;
  v4 = (unsigned __int8 *)(a1 + 330);
  do
  {
    v1 += *v4++;
    --v3;
  }
  while ( v3 != 0 );
  if ( v1 <= 512 )
  {
    v5 = byte_CF260;
    for ( i = 16; i != 0; --i )
    {
      *v5 = *result++;
      v5 += 288;
    }
  }
  return result;
}

