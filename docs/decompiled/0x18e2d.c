// sub_18E2D @ 0x18e2d size 0x13a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_18E2D@<eax>(int a1@<eax>)
{
  int result; // eax
  _DWORD *v3; // esi
  int v4; // ecx
  int v5; // edx
  int v6; // ebx
  _WORD *v7; // ecx

  result = 0;
  if ( dword_CB8E8 != 0 )
  {
    v3 = (_DWORD *)(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 32);
    v3[2198] = dword_CB8FC;
    v4 = dword_CB900;
    v3[2199] = a1;
    v3[2210] = v4;
    if ( a1 >> 7 > 0 )
    {
      memset32((void *)(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8832), 128, a1 >> 7);
      result = a1 >> 7;
    }
    *(_DWORD *)(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 32 + 4 * result + 0x2260) = 0;
    sub_27F76(1);
    sub_173B3(5, 0, 1);
    sub_2A022();
    sub_173B3(5, 4 * a1, 0);
    result = sub_27F76(0);
    v5 = dword_CB8E8;
    v6 = 0;
    if ( dword_CB8E8 > 0 )
    {
      v7 = (_WORD *)(((unsigned int)dword_C9638 & 0xFFFFFFE0) + 8744);
      do
      {
        result = dword_CB8EC[v6];
        if ( (*(_BYTE *)(result + 26) & 8) != 0 )
        {
          *(_WORD *)(result + 148) = *(v7 - 4);
          *(_WORD *)(result + 160) = *v7;
          *(_WORD *)(result + 172) = v7[4];
          *(_WORD *)(result + 184) = v7[8];
          *(_WORD *)(result + 196) = v7[12];
          *(_WORD *)(result + 208) = v7[16];
          *(_WORD *)(result + 220) = v7[20];
          *(_WORD *)(result + 136) = v7[24];
          *(_WORD *)(result + 128) = v7[32];
          *(_WORD *)(result + 132) = v7[36];
        }
        ++v6;
        ++v7;
      }
      while ( v6 < v5 );
    }
    dword_CB8E8 = 0;
  }
  return result;
}

