// sub_106AC @ 0x106ac size 0x9e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_106AC(_DWORD *this, int a2, int a3)
{
  int v4; // ebx
  _DWORD *v5; // edi
  _DWORD *v6; // edi
  _DWORD *v7; // edi
  _DWORD *v8; // edi
  _DWORD *v9; // esi
  int i; // [esp+18h] [ebp+Ch]
  int j; // [esp+18h] [ebp+Ch]
  int k; // [esp+18h] [ebp+Ch]
  int m; // [esp+18h] [ebp+Ch]

  *(this + 731) = 0;
  *this = a3;
  *(this + 1) = a2;
  sub_12374(this + 2);
  v4 = 16;
  v5 = this + 10;
  for ( i = 16; i != 0; --i )
  {
    sub_12374(v5);
    v5 += 8;
  }
  v6 = this + 138;
  for ( j = 16; j != 0; --j )
  {
    sub_12374(v6);
    v6 += 10;
  }
  v7 = this + 298;
  for ( k = 16; k != 0; --k )
  {
    sub_12374(v7);
    v7 += 8;
  }
  v8 = this + 426;
  for ( m = 16; m != 0; --m )
  {
    sub_12374(v8);
    v8 += 8;
  }
  v9 = this + 554;
  do
  {
    sub_12374(v9);
    v9 += 8;
    --v4;
  }
  while ( v4 != 0 );
  return 0;
}

