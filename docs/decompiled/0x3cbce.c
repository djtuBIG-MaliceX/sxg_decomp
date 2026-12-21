// sub_3CBCE @ 0x3cbce size 0x1f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char *__stdcall sub_3CBCE(int a1)
{
  char *result; // eax
  char *v2; // ecx
  int i; // esi
  char v4; // dl

  result = byte_CF260;
  v2 = &byte_F5128;
  for ( i = 64; i != 0; --i )
  {
    v4 = *result;
    result += 288;
    *v2++ = v4;
  }
  return result;
}

