// sub_3CBED @ 0x3cbed size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3CBED(int a1)
{
  int v1; // edx
  __int16 v2; // cx
  char *v3; // eax
  __int16 v4; // si
  int v5; // ecx

  v1 = 64;
  v2 = 0;
  v3 = byte_CF260;
  do
  {
    v4 = (unsigned __int8)*v3;
    v3 += 288;
    v2 += v4;
    --v1;
  }
  while ( v1 != 0 );
  if ( v2 > 512 )
  {
    v3 = (char *)*(unsigned __int8 *)(a1 + 320);
    v5 = 9 * (_DWORD)v3;
    LOBYTE(v3) = byte_F5128[(_DWORD)v3];
    byte_CF260[32 * v5] = (char)v3;
  }
  return (char)v3;
}

