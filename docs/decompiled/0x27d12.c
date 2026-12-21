// sub_27D12 @ 0x27d12 size 0x17c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_27D12(int a1)
{
  unsigned int v2; // eax
  unsigned __int64 LowPart; // rax
  DWORD v4; // edi
  DWORD v5; // ebx
  unsigned int v6; // esi
  int v7; // eax
  union _LARGE_INTEGER PerformanceFrequency; // [esp+4h] [ebp-8h] BYREF

  if ( sub_16220() == 0 )
    return 0;
  switch ( a1 )
  {
    case 0:
      KeQueryPerformanceCounter(&PerformanceFrequency);
      LowPart = PerformanceFrequency.LowPart;
      dword_CEACC = PerformanceFrequency.LowPart;
      if ( PerformanceFrequency.LowPart <= 0x4C4B40 )
      {
        dword_CEABC = 1;
        dword_CEAC8 = 0;
        dword_CEAB0 = 0;
        dword_CEAD0 = 500 * (PerformanceFrequency.LowPart / 0x3E8);
        v4 = sub_27CB6().LowPart;
        v5 = sub_27CF1();
        do
          v6 = sub_27CB6().LowPart - v4;
        while ( v6 < 0x1F4 );
        v7 = (sub_27CF1() - v5) / (1000 * v6);
        dword_CEAC4 = v7;
        goto LABEL_20;
      }
      dword_CEABC = 0;
LABEL_19:
      v7 = LowPart / (unsigned int)&unk_F4240;
LABEL_20:
      dword_CEAB4 = v7;
      return 0;
    case 1:
      if ( dword_CEABC != 0 )
      {
        dword_CEAB8 = sub_27CE0().LowPart;
        dword_CEAC0 = sub_27CF1();
      }
      return 0;
    case 2:
      if ( dword_CEABC != 0 )
      {
        dword_CEAC8 += sub_27CE0().LowPart - dword_CEAB8;
        dword_CEAB0 += sub_27CF1() - dword_CEAC0;
        if ( dword_CEAC8 >= (unsigned int)dword_CEAD0 )
        {
          v2 = dword_CEAB0 / (unsigned int)dword_CEAC8;
          dword_CEAC8 = 0;
          dword_CEAB0 = 0;
          dword_CEAB4 = dword_CEACC * v2 / (unsigned int)&unk_F4240;
        }
        dword_CEAC4 = dword_CEAB4;
        return 0;
      }
      KeQueryPerformanceCounter(&PerformanceFrequency);
      LowPart = PerformanceFrequency.LowPart;
      goto LABEL_19;
    case 3:
      return dword_CEAB4;
    default:
      return 0;
  }
}

