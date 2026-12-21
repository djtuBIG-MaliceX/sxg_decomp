// sub_30655 @ 0x30655 size 0x50
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_30655()
{
  int v0; // eax
  int v1; // esi
  int v2; // eax
  int v3; // esi
  int v4; // eax
  int v5; // esi

  v0 = dword_E8B24;
  if ( dword_E8B24 != 0 )
  {
    do
    {
      v1 = *(_DWORD *)(v0 + 36);
      sub_30C82(v0);
      v0 = v1;
    }
    while ( v1 != 0 );
  }
  v2 = dword_E8A0C;
  if ( dword_E8A0C != 0 )
  {
    do
    {
      v3 = *(_DWORD *)(v2 + 100);
      sub_3149E(v2);
      v2 = v3;
    }
    while ( v3 != 0 );
  }
  v4 = dword_E8A10;
  if ( dword_E8A10 != 0 )
  {
    do
    {
      v5 = *(_DWORD *)(v4 + 784);
      sub_31E19(v4);
      v4 = v5;
    }
    while ( v5 != 0 );
  }
  return 0;
}

