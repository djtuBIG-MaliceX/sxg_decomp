// sub_128AA @ 0x128aa size 0x5e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_128AA(int a1, int a2)
{
  int v2; // eax
  int v3; // ebx

  KefAcquireSpinLockAtDpcLevel((PKSPIN_LOCK)(a1 + 140));
  v2 = *(_DWORD *)(a1 + 136);
  v3 = 0;
  if ( v2 != 0 )
  {
    while ( *(_DWORD *)(v2 + 24) != 0 )
      v2 = *(_DWORD *)(v2 + 24);
    *(_DWORD *)(v2 + 24) = a2;
  }
  else
  {
    *(_DWORD *)(a1 + 136) = a2;
    v3 = 1;
  }
  KefReleaseSpinLockFromDpcLevel((PKSPIN_LOCK)(a1 + 140));
  if ( v3 != 0 )
    ExQueueWorkItem((PWORK_QUEUE_ITEM)(a1 + 144), CriticalWorkQueue);
  return 0;
}

