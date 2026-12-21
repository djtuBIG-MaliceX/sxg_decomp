// sub_1158C @ 0x1158c size 0xf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __thiscall sub_1158C(_DWORD *this, unsigned int a2)
{
  __int64 *v2; // edi
  unsigned int v3; // eax
  int v4; // esi
  int v5; // ecx

  v5 = *(this + 9);
  if ( v5 != 0 )
  {
    v2 = (__int64 *)v5;
    v3 = *(_DWORD *)(v5 + 88);
    if ( a2 != v3 )
    {
      if ( a2 <= 2 * v3 )
      {
        if ( a2 <= v3 )
          v4 = -(2 * a2 < v3) - 1;
        else
          v4 = 1;
      }
      else
      {
        v4 = 2;
      }
      *(_DWORD *)(v5 + 88) = a2;
      sub_110E8((_QWORD *)(v5 + 64), v4);
      sub_111F4(v2, v4);
      sub_111F4(v2 + 4, v4);
    }
  }
}

