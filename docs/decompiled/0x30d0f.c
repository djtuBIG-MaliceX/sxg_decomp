// sub_30D0F @ 0x30d0f size 0x19b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30D0F(int a1, int a2, int a3)
{
  *(_DWORD *)(a2 + 84) = sub_2FC38(a1) & 0xFFFFFF;
  *(_DWORD *)(a2 + 80) = sub_2FBAB(a1);
  *(_BYTE *)(a2 + 1) = 1;
  *(_BYTE *)a2 = 127;
  *(_DWORD *)(a2 + 92) = a3;
  *(_BYTE *)(a2 + 88) = 0;
  *(_BYTE *)(a2 + 89) = 0;
  *(_WORD *)(a2 + 104) = 0;
  *(_DWORD *)(a2 + 108) = 0;
  *(_DWORD *)(a2 + 112) = 0;
  *(_DWORD *)(a2 + 116) = 0;
  *(_DWORD *)(a2 + 120) = 0;
  *(_DWORD *)(a2 + 124) = 0;
  *(_DWORD *)(a2 + 128) = 0;
  *(_DWORD *)(a2 + 132) = 0;
  *(_DWORD *)(a2 + 136) = 0;
  *(_WORD *)(a2 + 140) = 0;
  *(_WORD *)(a2 + 142) = 0;
  *(_BYTE *)(a2 + 2) = -1;
  *(_BYTE *)(a2 + 3) = 0;
  *(_BYTE *)(a2 + 4) = 127;
  *(_BYTE *)(a2 + 5) = 1;
  *(_BYTE *)(a2 + 6) = 127;
  *(_BYTE *)(a2 + 7) = 1;
  *(_BYTE *)(a2 + 8) = 1;
  *(_BYTE *)(a2 + 9) = 63;
  *(_BYTE *)(a2 + 10) = 0;
  *(_BYTE *)(a2 + 11) = 0;
  *(_BYTE *)(a2 + 12) = 0;
  *(_BYTE *)(a2 + 13) = 0;
  *(_BYTE *)(a2 + 14) = 0;
  *(_BYTE *)(a2 + 15) = 64;
  *(_BYTE *)(a2 + 16) = 64;
  *(_BYTE *)(a2 + 17) = 0;
  *(_BYTE *)(a2 + 18) = 60;
  *(_BYTE *)(a2 + 19) = 2;
  strcpy((char *)(a2 + 20), "@@@<????@@@@@\b");
  *(_BYTE *)(a2 + 35) = 127;
  *(_BYTE *)(a2 + 36) = 124;
  *(_BYTE *)(a2 + 37) = 125;
  *(_BYTE *)(a2 + 38) = 126;
  *(_BYTE *)(a2 + 39) = 127;
  qmemcpy((void *)(a2 + 40), "@@@@@@@@????@@@@@", 17);
  *(_BYTE *)(a2 + 57) = 127;
  *(_BYTE *)(a2 + 58) = 124;
  *(_BYTE *)(a2 + 59) = 125;
  *(_BYTE *)(a2 + 60) = 126;
  *(_BYTE *)(a2 + 61) = 127;
  *(_BYTE *)(a2 + 62) = 64;
  *(_BYTE *)(a2 + 63) = 64;
  *(_BYTE *)(a2 + 64) = 64;
  *(_BYTE *)(a2 + 65) = 64;
  *(_BYTE *)(a2 + 66) = 0;
  *(_BYTE *)(a2 + 67) = 7;
  *(_BYTE *)(a2 + 68) = 64;
  *(_BYTE *)(a2 + 69) = 60;
  *(_BYTE *)(a2 + 70) = 0;
  *(_BYTE *)(a2 + 71) = 63;
  *(_BYTE *)(a2 + 72) = 63;
  *(_BYTE *)(a2 + 73) = 63;
  *(_BYTE *)(a2 + 74) = 63;
  *(_BYTE *)(a2 + 75) = 127;
  *(_BYTE *)(a2 + 76) = 127;
  *(_BYTE *)(a2 + 77) = 0;
  *(_BYTE *)(a2 + 78) = 0;
  *(_BYTE *)(a2 + 79) = 64;
  return 0;
}

