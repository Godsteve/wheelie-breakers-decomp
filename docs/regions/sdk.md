# SDK range: 0x80004000-0x80006500 and 0x80124C00-0x80184000

1537 of 1540 functions are named: 1278 proven, 199 likely, 60 guess. 280 data objects are named.
decomp-toolkit signatures already gave 361 of the functions. Structs are in `docs/structs/sdk.h`.

Library builds, from the version strings: OS, DVD, VI, AI, AX, DSP, EXI, SI, SC and ENC are from Aug 8 2007. GX, NAND and WPAD are from Dec 11 2007.

## What each part does

- **runtime, msl, fdlibm**: start code, C++ exceptions and casts, 64 bit math, the C library and math functions.
- **TRK**: Metrowerks debugger stub. The game does not need it. Inside a source file the functions are in reverse order.
- **rvl/os**: threads, alarms, heaps, interrupts, reset and return to the Wii Menu. OSExec, OSLaunch and OSPlayTime start other titles and enforce play time limits.
- **rvl/dvd**: `dvdfs.c` opens files, `dvd.c` is a chain of callbacks that ends in `stateReady`, and `dvd_broadway.c` sends one DI ioctl per `DVDLow` function.
- **rvl/ax, axfx, dsp, ai**: 96 voice mixer, high quality reverb, DSP tasks, audio DMA.
- **rvl/gx**: graphics register writers. Most set a field in `__GXData` and write to the FIFO at 0xCC008000.
- **rvl/fs, ipc, nand, sc**: save files over `/dev/fs`, and the console settings in SYSCONF.
- **rvl/wpad, wud**: Wii Remote. WUD handles Bluetooth pairing. WPAD keeps one `WPADControlBlock` per channel (`__wpadCB` at 0x802CF510), and `WPADiHIDParser` picks a parser by report id.

## Source files

Borders between files are inferred from function order and content. Only a few paths (vi.c, GCN_mem_alloc.c and similar) come from strings.

| File | First function | Last function | Named |
|---|---|---|---|
| runtime/__start.c | 80004000 | 80004304 | 8 |
| runtime/mem.c | 80004338 | 8000443C | 3 |
| TRK/mem_TRK.c | 8000446C | 8000449C | 2 |
| TRK/targimpl_vectors.s | 800044C0 | 800063F4 | 2 |
| rvl/base/PPCArch.c | 80124C20 | 80124D34 | 23 |
| rvl/db/db.c | 80124D84 | 80124E1C | 5 |
| rvl/os/OS.c | 80124E6C | 8012625C | 19 |
| rvl/os/OSAlarm.c | 8012627C | 80126A58 | 12 |
| rvl/os/OSAlloc.c | 80126A60 | 80126CFC | 6 |
| rvl/os/OSArena.c | 80126D68 | 80126DC8 | 13 |
| rvl/os/OSAudioSystem.c | 80126DFC | 801271E4 | 3 |
| rvl/os/OSCache.c | 801272B0 | 801277A8 | 20 |
| rvl/os/OSContext.c | 801278E0 | 80128120 | 15 |
| rvl/os/OSError.c | 80128168 | 801285AC | 5 |
| rvl/os/OSExec.c | 8012889C | 80129D2C | 11 |
| rvl/os/OSFatal.c | 80129F0C | 8012A544 | 4 |
| rvl/os/OSFont.c | 8012AB44 | 8012B57C | 8 |
| rvl/os/OSInterrupt.c | 8012B80C | 8012BF40 | 11 |
| rvl/os/OSLink.c | 8012BF90 | 8012BF90 | 1 |
| rvl/os/OSMessage.c | 8012BFA8 | 8012C1AC | 4 |
| rvl/os/OSMemory.c | 8012C27C | 8012C9E0 | 17 |
| rvl/os/OSMutex.c | 8012CA90 | 8012CCD8 | 5 |
| rvl/os/OSReboot.c | 8012CD94 | 8012CE00 | 2 |
| rvl/os/OSReset.c | 8012CE14 | 8012D6A0 | 14 |
| rvl/os/OSRtc.c | 8012D6BC | 8012E038 | 9 |
| rvl/os/OSSemaphore.c | 8012E148 | 8012E260 | 4 |
| rvl/os/OSSync.c | 8012E2C0 | 8012E2E0 | 2 |
| rvl/os/OSThread.c | 8012E340 | 8012F818 | 23 |
| rvl/os/OSTime.c | 8012F8CC | 8012FB18 | 6 |
| rvl/os/OSUtf.c | 8012FCE0 | 8012FED8 | 4 |
| rvl/os/OSIpc.c | 8012FF18 | 8012FF28 | 3 |
| rvl/os/OSStateTM.c | 8012FF40 | 801304A0 | 11 |
| rvl/os/OSPlayRecord.c | 801305F4 | 80130B04 | 4 |
| rvl/os/OSStateFlags.c | 80130CEC | 80130DD0 | 2 |
| rvl/os/OSNet.c | 80130EF8 | 80131540 | 9 |
| rvl/os/OSNandbootInfo.c | 8013155C | 8013160C | 2 |
| rvl/os/OSPlayTime.c | 80131764 | 80131EA4 | 8 |
| rvl/os/OSLaunch.c | 80131FFC | 80132CB4 | 8 |
| runtime/__ppc_eabi_init.c | 80132DBC | 80132E24 | 3 |
| rvl/mtx/mtx.c | 80132E70 | 80133938 | 18 |
| rvl/mtx/mtxvec.c | 801339C0 | 801339C0 | 1 |
| rvl/mtx/mtx44.c | 80133A14 | 80133C34 | 4 |
| rvl/mtx/vec.c | 80133CAC | 80133EE4 | 10 |
| rvl/mtx/quat.c | 80133F0C | 80134148 | 4 |
| rvl/dvd/dvdfs.c | 801342E4 | 8013509C | 14 |
| rvl/dvd/dvd.c | 801350A4 | 80139B74 | 53 |
| rvl/dvd/dvdqueue.c | 80139B78 | 80139D70 | 6 |
| rvl/dvd/dvderror.c | 80139DD0 | 8013A66C | 13 |
| rvl/dvd/dvdidutils.c | 8013A6D4 | 8013A6D4 | 1 |
| rvl/dvd/dvdFatal.c | 8013A7C4 | 8013A904 | 4 |
| rvl/dvd/dvdDeviceError.c | 8013A91C | 8013A92C | 2 |
| rvl/dvd/dvd_broadway.c | 8013ABB4 | 8013CFF8 | 30 |
| rvl/vi/vi.c | 8013D000 | 8013F92C | 25 |
| rvl/vi/i2c.c | 8013F93C | 8013FD88 | 3 |
| rvl/vi/vi3in1.c | 80140358 | 801415D0 | 13 |
| rvl/pad/Pad.c | 801419FC | 801419FC | 1 |
| rvl/ai/ai.c | 80141A58 | 80141DF8 | 11 |
| rvl/ax/AX.c | 80141FBC | 80142010 | 2 |
| rvl/ax/AXAlloc.c | 80142018 | 80142434 | 9 |
| rvl/ax/AXAux.c | 801424D0 | 80142CD4 | 22 |
| rvl/ax/AXCL.c | 80142CE8 | 80143764 | 12 |
| rvl/ax/AXOut.c | 8014376C | 80143F0C | 12 |
| rvl/ax/AXSPB.c | 80143F64 | 80144218 | 6 |
| rvl/ax/AXVPB.c | 80144384 | 80145118 | 12 |
| rvl/ax/AXProf.c | 80145120 | 80145120 | 1 |
| rvl/axfx/AXFXReverbHi.c | 80145160 | 801451E8 | 3 |
| rvl/axfx/AXFXReverbHiExp.c | 801451EC | 80145EB0 | 10 |
| rvl/axfx/AXFXHooks.c | 801461D4 | 801461F8 | 4 |
| rvl/dsp/dsp.c | 8014620C | 8014638C | 8 |
| rvl/dsp/dsp_debug.c | 80146448 | 80146448 | 1 |
| rvl/dsp/dsp_task.c | 80146498 | 80146C98 | 5 |
| rvl/gx/GXInit.c | 80146D2C | 801475E4 | 6 |
| rvl/gx/GXFifo.c | 80147EF8 | 80148714 | 9 |
| rvl/gx/GXAttr.c | 801488B4 | 80149384 | 11 |
| rvl/gx/GXMisc.c | 801493A8 | 80149AB0 | 18 |
| rvl/gx/GXGeometry.c | 80149B14 | 8014A0CC | 10 |
| rvl/gx/GXFrameBuf.c | 8014A0F0 | 8014AAF8 | 14 |
| rvl/gx/GXLight.c | 8014AB30 | 8014B17C | 14 |
| rvl/gx/GXTexture.c | 8014B220 | 8014BE98 | 29 |
| rvl/gx/GXBump.c | 8014C1EC | 8014C614 | 9 |
| rvl/gx/GXTev.c | 8014C638 | 8014CC94 | 16 |
| rvl/gx/GXPixel.c | 8014CCB8 | 8014D3AC | 13 |
| rvl/gx/GXDisplayList.c | 8014D41C | 8014D41C | 1 |
| rvl/gx/GXTransform.c | 8014D490 | 8014D924 | 16 |
| rvl/gx/GXPerf.c | 8014D9AC | 8014E1D8 | 2 |
| msl/string.c | 8014E1E8 | 8014E1E8 | 1 |
| runtime/__va_arg.c | 8014E204 | 8014E204 | 1 |
| runtime/global_destructor_chain.c | 8014E2CC | 8014E2E4 | 2 |
| runtime/New_handlers.cpp | 8014E32C | 8014E340 | 4 |
| runtime/CPlusLibPPC.cpp | 8014E34C | 8014E588 | 2 |
| runtime/NMWException.cpp | 8014E68C | 8014E8B8 | 4 |
| runtime/ptmf.c | 8014E938 | 8014E968 | 2 |
| runtime/runtime.c | 8014E990 | 8014F008 | 12 |
| runtime/__init_cpp_exceptions.cpp | 8014F0B0 | 8014F0EC | 2 |
| runtime/Gecko_ExceptionPPC.cpp | 8014F120 | 8015085C | 14 |
| msl/GCN_mem_alloc.c | 80150868 | 80150868 | 1 |
| msl/alloc.c | 80150920 | 80150D04 | 4 |
| msl/ansi_files.c | 80150E34 | 80150ED8 | 2 |
| msl/ansi_fp.c | 80150F44 | 80152104 | 10 |
| msl/arith.c | 801528B4 | 801528B4 | 1 |
| msl/buffer_io.c | 801528C4 | 801528EC | 2 |
| msl/direct_io.c | 801529A4 | 801529A4 | 1 |
| msl/file_io.c | 80152CAC | 80152D68 | 2 |
| msl/extras.c | 80152E9C | 80152E9C | 1 |
| msl/file_pos.c | 80152F5C | 80153008 | 3 |
| msl/mbstring.c | 801531CC | 8015324C | 4 |
| msl/mem.c | 80153304 | 80153428 | 4 |
| msl/mem_funcs.c | 80153474 | 80153698 | 4 |
| msl/math_api.c | 80153744 | 801537C0 | 3 |
| msl/misc_io.c | 80153840 | 80153840 | 1 |
| msl/printf.c | 80153850 | 80155B48 | 14 |
| msl/qsort.c | 80155C18 | 80155C18 | 1 |
| msl/rand.c | 80155D88 | 80155DA8 | 2 |
| msl/scanf.c | 80155DB0 | 80157254 | 4 |
| msl/signal.c | 8015731C | 8015731C | 1 |
| msl/string.c | 801573CC | 801577F8 | 9 |
| msl/strtold.c | 80157864 | 80158C58 | 2 |
| msl/strtoul.c | 80158CDC | 801595D0 | 3 |
| msl/wstring.c | 80159694 | 801596F4 | 3 |
| msl/wchar_io.c | 80159728 | 80159728 | 1 |
| msl/uart_console_io_gcn.c | 801597AC | 8015987C | 2 |
| msl/abort_exit.c | 80159884 | 80159884 | 1 |
| msl/math_ppc.c | 801598B8 | 801598B8 | 1 |
| msl/extras.c | 801598F8 | 801599A0 | 2 |
| fdlibm/e_acos.c | 801599A4 | 801599A4 | 1 |
| fdlibm/e_asin.c | 80159C68 | 80159C68 | 1 |
| fdlibm/e_atan2.c | 80159F00 | 80159F00 | 1 |
| fdlibm/e_fmod.c | 8015A170 | 8015A170 | 1 |
| fdlibm/e_log.c | 8015A4A0 | 8015A4A0 | 1 |
| fdlibm/e_log10.c | 8015A754 | 8015A754 | 1 |
| fdlibm/e_pow.c | 8015A868 | 8015A868 | 1 |
| fdlibm/e_rem_pio2.c | 8015B0B0 | 8015B0B0 | 1 |
| fdlibm/k_cos.c | 8015B448 | 8015B448 | 1 |
| fdlibm/k_rem_pio2.c | 8015B558 | 8015B558 | 1 |
| fdlibm/k_sin.c | 8015CC64 | 8015CC64 | 1 |
| fdlibm/k_tan.c | 8015CD24 | 8015CD24 | 1 |
| fdlibm/s_atan.c | 8015CF7C | 8015CF7C | 1 |
| fdlibm/s_ceil.c | 8015D1BC | 8015D1BC | 1 |
| fdlibm/s_copysign.c | 8015D2FC | 8015D2FC | 1 |
| fdlibm/s_cos.c | 8015D328 | 8015D328 | 1 |
| fdlibm/s_floor.c | 8015D3FC | 8015D3FC | 1 |
| fdlibm/s_frexp.c | 8015D540 | 8015D540 | 1 |
| fdlibm/s_ldexp.c | 8015D5C8 | 8015D5C8 | 1 |
| fdlibm/s_modf.c | 8015D734 | 8015D734 | 1 |
| fdlibm/s_sin.c | 8015D830 | 8015D830 | 1 |
| fdlibm/s_tan.c | 8015D908 | 8015D908 | 1 |
| fdlibm/w_math.c | 8015D980 | 8015DBE8 | 10 |
| rvl/exi/EXIBios.c | 8015DBEC | 8015F0D4 | 19 |
| rvl/exi/EXIUart.c | 8015F480 | 8015F7B4 | 3 |
| rvl/si/SIBios.c | 8015F940 | 80160A20 | 11 |
| TRK/mainloop.c | 80160A28 | 80160A28 | 1 |
| TRK/nubevent.c | 80160B20 | 80160CF0 | 5 |
| TRK/nubinit.c | 80160D48 | 80160D94 | 3 |
| TRK/msg.c | 80160ECC | 80160ECC | 1 |
| TRK/msgbuf.c | 80160EF8 | 801616C0 | 14 |
| TRK/serpoll.c | 80161734 | 80161810 | 5 |
| TRK/usr_put.c | 801618E0 | 801618E4 | 2 |
| TRK/dispatch.c | 8016196C | 80161AAC | 2 |
| TRK/msghndlr.c | 80161AB4 | 80162B80 | 16 |
| TRK/support.c | 80162B90 | 80163024 | 5 |
| TRK/mutex_TRK.c | 80163244 | 80163254 | 3 |
| TRK/notify.c | 8016325C | 8016325C | 1 |
| TRK/flush_cache.c | 801632F4 | 801632F4 | 1 |
| TRK/mem_TRK.c | 8016332C | 8016332C | 1 |
| TRK/string_TRK.c | 801633E4 | 801633E4 | 1 |
| TRK/targimpl.c | 80163400 | 80164E18 | 29 |
| TRK/targsupp.s | 80164E20 | 80164E38 | 4 |
| TRK/mpc_7xx_603e.s | 80164E40 | 80164FF8 | 2 |
| TRK/mslsupp.c | 801651B0 | 8016526C | 2 |
| TRK/dolphin_trk.c | 80165328 | 80165624 | 7 |
| TRK/main_TRK.c | 80165644 | 80165644 | 1 |
| TRK/dolphin_trk_glue.c | 80165688 | 80165B8C | 16 |
| TRK/udp_cc.c | 80165B98 | 80165BD8 | 9 |
| TRK/gdev_cc.c | 80165BE0 | 80165E18 | 10 |
| TRK/MWTrace.c | 80165E54 | 80165E54 | 1 |
| TRK/CircleBuffer.c | 80165EA0 | 80166100 | 4 |
| TRK/MWCriticalSection_gc.cpp | 80166108 | 8016615C | 3 |
| TRK/DebuggerDriver.c | 80166160 | 80166B40 | 15 |
| rvl/mem/mem_heapCommon.c | 80166C20 | 80166F20 | 3 |
| rvl/mem/mem_expHeap.c | 8016708C | 8016772C | 8 |
| rvl/mem/mem_frameHeap.c | 801677F8 | 80167B40 | 6 |
| rvl/mem/mem_allocator.c | 80167BF4 | 80167C2C | 5 |
| rvl/mem/mem_list.c | 80167C48 | 80167D3C | 4 |
| rvl/uart/UART.c | 80167D5C | 80167EA0 | 3 |
| rvl/fs/fs.c | 801680CC | 8016946C | 24 |
| rvl/ipc/ipcMain.c | 801694FC | 801695C0 | 7 |
| rvl/ipc/strnlen.c | 801695C8 | 801695C8 | 1 |
| rvl/ipc/ipcclt.c | 801695F4 | 8016AB54 | 20 |
| rvl/ipc/memory.c | 8016AE50 | 8016B188 | 4 |
| rvl/ipc/ipcProfile.c | 8016B374 | 8016B4BC | 4 |
| rvl/nand/nand.c | 8016B538 | 8016C2AC | 23 |
| rvl/nand/NANDOpenClose.c | 8016C3C0 | 8016D0D0 | 17 |
| rvl/nand/NANDCore.c | 8016D27C | 8016DFE0 | 22 |
| rvl/nand/NANDCheck.c | 8016E0BC | 8016E38C | 5 |
| rvl/sc/scsystem.c | 8016E484 | 8016FF34 | 23 |
| rvl/sc/scapi.c | 8017026C | 80170694 | 18 |
| rvl/sc/scapi_prdinfo.c | 8017069C | 8017088C | 3 |
| rvl/wenc/wenc.c | 80170910 | 80170910 | 1 |
| rvl/arc/arc.c | 80170BE8 | 80171558 | 12 |
| rvl/cx/CXStreamingUncompression.c | 80171560 | 80171594 | 2 |
| rvl/cx/CXUncompression.c | 80171950 | 80171950 | 1 |
| rvl/enc/encutility.c | 80171990 | 80171ABC | 3 |
| rvl/enc/encunicode.c | 80171BCC | 80171EE8 | 3 |
| rvl/wpad/WPAD.c | 80171F8C | 80178DBC | 58 |
| rvl/wpad/WPADHIDParser.c | 80178FF0 | 8017ECAC | 28 |
| rvl/wpad/WPADEncrypt.c | 8017ECB0 | 8017FA98 | 3 |
| rvl/wpad/WPADMem.c | 8017FD58 | 80180748 | 10 |
| rvl/wpad/debug_msg.c | 80180800 | 80180800 | 1 |
| rvl/wud/WUD.c | 80180850 | 80183FF0 | 54 |

## Open questions

- Three functions have no name: 0x80124C00 sets a flag at +0xBC and is probably game code, 0x80126048 is a 4 byte stub in OS.c, and 0x801740E4 in WPAD.c only returns 1.
- The DVD callbacks from `stateCheckID` to `cbForStateCoverClosedReadID` are named by their job. The real SDK names are not known.
- The unnamed-by-string static functions in OSExec.c and OSLaunch.c are guesses, as are the four EXI helpers at the end of TRK/DebuggerDriver.c.
- `TRKDoSupportMask` and `TRKDoVersions` both only return 0, so their order is a guess.
- `WPADGetDpdSensitivity` (0x80174144) returns a byte loaded from SC. Which setting it is, is not known.
- WUD.c goes on past 0x80184000. 0x80184148 looks like `WUDIsBusy`, but it is outside this range.
- `__GXData` at 0x803B55F0 is the constant pointer. The fields of the block it points to are not mapped.
- Struct sizes are open for AXVPB, AXFX_REVERBHI_EXP, DSPTaskInfo and WPADControlBlock.

## Names marked guess

- 80128A1C Utf16ToArg: converts bytes to two hex digits each
- 80128B74 PackInstallerArgs: as PackArgs, but odd arguments are hex encoded UTF-16
- 80128D7C OSExec_Callback: sets a done flag to 1
- 80128DB4 OSExec_OpenGamePartition: reads the partition table, checks ticket and play time, opens the partition; string OSExec(): The specified game doesn't exist
- 8012B2C4 OSFont_ParseString: default string parser for ANSI/SJIS, installed by OSLoadFont
- 8012B3C0 OSFont_ParseStringUtf: string parser with UTF-8/16/32 cases
- 80131540 NWC24iRequestShutdownCallback: stores the async result and clears the busy flag
- 8013217C __OSCheckCompanyCode: compares owner/company of /title/%08x/%08x/data
- 80132364 __OSGetValidTicketIndex: picks the ticket view with usable play time
- 80132754 __OSLaunchTitle: selects a ticket view and calls ES launch
- 80132870 LaunchCommon: checks firmware, company and country code, writes boot info, launches
- 80132CB4 __OSReturnToMenul: variadic launch, used by OSReturnToSetting
- 801355AC DVD_FatalAlarmHandler: alarm handler that calls __DVDPrintFatalMessage
- 801356C0 cbForStoreErrorCode1: stops the motor, then cbForStateError
- 801356D4 cbForStoreErrorCode2: resets the drive, then cbForStateError
- 801365F8 cbForStateReadingTOC: first callback of stateCheckID: reads the partition table
- 80136798 cbForStateReadingPartitionInfo: finds and opens the game partition
- 80136C10 cbForStateOpenPartition: reads the partition header
- 80136D98 cbForStateOpenPartition2: finishes after opening the partition
- 801370C4 cbForStateReadingBI2: checks the FST size, then stateReadingFST
- 80137258 __DVDResetDriveForNewDisk: clears the waiting queue and resets the drive; called on cover close
- 8013731C stateDownRotation: sets the drive speed or reads the disk id
- 8013756C cbForReset: reset callback that starts the ResetAlarm
- 80137650 cbForSetMaximumRotation: callback after the first speed setting
- 80137718 cbForDownRotation: second callback, reads the disk id
- 80137958 stateCoverClosed_CMD: reads the disk id again
- 80137AD0 cbForStateCoverClosedReadID: calls stateCheckID after the disk id read
- 80139B6C __DVDStopMotorAsync: returns TRUE, asked by __VIRetraceHandler
- 80139B74 DVD_OnRetrace: empty hook called by __VIRetraceHandler
- 80141578 VISetRGBModeImm: sets a change bit in the encoder flags
- 801480E4 CPGPLinkCheck: compares CPU and GP FIFO ranges and prints both
- 8014F3BC ExPPC_NextAction: steps to the next action or frame
- 8014F56C ExPPC_PopStackFrame: restores registers of one frame
- 801501E8 ExPPC_LongJump: restores all registers and jumps to the catch block
- 801618E4 usr_puts_serial: writes text with OSReport while the connected flag is off
- 80162948 TRKDoSupportMask: returns 0, order in msghndlr.c
- 80162950 TRKDoVersions: returns 0, order in msghndlr.c
- 8016677C __DBEXIInit: masks the interrupt and resets the EXI device
- 80166838 __DBReadMailbox: reads the mailbox word
- 8016695C __DBWriteMailbox: writes the mailbox word
- 80166A60 __DBReadBuffer: EXI block read
- 80166B40 __DBWriteBuffer: EXI block write
- 80167D5C UART_InitDevice: finds the barnacle device and sets its register
- 8016D0D0 NANDSimpleSafeCancel: cancels a simple safe open
- 8016E0BC NANDSecretGetUsage: usage output for one path
- 8016EE1C FinishFromReload: NANDPrivateOpenAsync for the next of two files
- 8016EF58 CloseCallbackFromReloadError: callback given to the final close
- 80172338 __wpadSendQueuedCommand: takes a queued command and sends it, disconnects after errors
- 801732D0 __wpadCheckStatusChange: copies the last status, feeds the idle timer, LED off when idle
- 80174144 WPADGetDpdSensitivity: returns the byte loaded from SC next to the motor and volume settings
- 80174330 firmwareCheckCallback: firmware check text, queues all setup commands
- 8017AC24 getGameInfo: copies the game data blocks
- 8017FD58 __wpadMemEndCallback: clears the busy flag and calls the user
- 8017FD8C __wpadMemWriteNextCallback: sends the next 16 bytes
- 8017FEFC __wpadMemWriteHeaderCallback: first copy done, starts the second copy
- 80180A58 WUDiIsSyncDisabled: first sync state: stops scans and waits
- 80181A5C __wudGetDevInfoNext: asks the name or features of the next unknown device
- 80183008 WUDiInstallRAMCallback: vendor command that writes the RAM patch in blocks
- 80183180 WUDiInstallPatchCallback: vendor command 0xFC4F with 0xD byte entries
- 801833B0 WUDiInstallPatchNextCallback: sends the other patch entries, then resets
