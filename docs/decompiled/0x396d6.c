// sub_396D6 @ 0x396d6 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_396D6()
{
  __int16 v0; // di
  char *v1; // esi
  __int16 v2; // di
  char *v3; // esi
  int result; // eax

  if ( byte_CF1E0 != 0 )
  {
    v0 = 0;
    v1 = byte_CF202;
    do
    {
      *(v1 - 1) = 0;
      *v1 = 0;
      v1[1] = 0;
      v1[2] = 0;
      *(v1 - 2) = 127;
      result = sub_39D3B(v0++);
      v1 += 7;
    }
    while ( v0 < 8 );
  }
  else
  {
    v2 = 0;
    v3 = byte_CF202;
    do
    {
      *(v3 - 2) = 0;
      *(v3 - 1) = 0;
      *v3 = 0;
      v3[1] = 0;
      v3[2] = 0;
      result = sub_39D3B(v2++);
      v3 += 7;
    }
    while ( v2 < 8 );
  }
  return result;
}

