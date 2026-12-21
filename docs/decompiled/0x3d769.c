// sub_3D769 @ 0x3d769 size 0x50
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3D769(int a1)
{
  char v1; // al

  if ( *(_BYTE *)(a1 + 313) == 8 && ((v1 = *(_BYTE *)(a1 + 304)) == 127 || word_D3A60 == 16 || (v1 & 0xF) == word_D3A60) )
  {
    *(_WORD *)(a1 + 292) = 0;
    *(_DWORD *)(a1 + 284) = sub_3D687;
  }
  else
  {
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
}

