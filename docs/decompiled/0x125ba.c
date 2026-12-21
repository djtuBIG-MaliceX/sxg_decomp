// sub_125BA @ 0x125ba size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __fastcall sub_125BA(_DWORD *a1)
{
  int v2; // eax

  v2 = a1[3];
  *(a1 - 1) = &off_40924;
  *a1 = &off_40914;
  if ( v2 != 0 )
  {
    (*(void (__stdcall **)(int))(*(_DWORD *)v2 + 8))(v2);
    a1[3] = 0;
  }
  nullsub_1((int)(a1 + 5));
  *(a1 != (_DWORD *)4 ? a1 : nullptr) = &off_41968;
}

