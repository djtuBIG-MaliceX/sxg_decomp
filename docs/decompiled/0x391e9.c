// sub_391E9 @ 0x391e9 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_391E9(__int16 a1)
{
  __int16 v1; // ax
  int v2; // ecx
  __int16 v3; // di
  int v4; // ebx
  char *v5; // esi

  v1 = a1;
  v2 = 148 * a1;
  v3 = (unsigned __int8)byte_D3B00[v2];
  if ( byte_D3B00[v2] != 0 )
  {
    v4 = (unsigned __int8)byte_D3B00[148 * a1];
    do
    {
      v5 = (char *)&unk_D3A80 + 148 * v1;
      sub_37BAA((int)v5);
      v1 = sub_3C8AC(v5);
      --v4;
    }
    while ( v4 != 0 );
  }
  return v3;
}

