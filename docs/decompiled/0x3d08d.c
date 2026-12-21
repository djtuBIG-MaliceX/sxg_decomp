// sub_3D08D @ 0x3d08d size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3D08D(int a1)
{
  char v1; // al

  if ( *(_BYTE *)(a1 + 3) != 1 )
  {
    v1 = sub_3C2CC(a1, *(_BYTE *)(*(_DWORD *)(a1 + 44) + 72));
    *(_BYTE *)(a1 + 110) = v1;
    *(_BYTE *)(a1 + 107) = v1;
  }
}

