#ifndef __MGS_CHARALST_H__
#define __MGS_CHARALST_H__

#include <stddef.h>     // for NULL
#include "charadef.h"   // for NEWCHARA, CHARA

/*---------------------------------------------------------------------------*/
/*  CHARA table entry defintions                                             */
/*---------------------------------------------------------------------------*/

/* end-of-table marker */
#define CHARA_END               { 0, NULL }

// TODO: We don't really need the source path listed for CHARA entries
// with decompiled functions (listing it next to the extern declaration
// is enough). Please don't remove the GV_StrCode("...") part, though.

#define CHARA_10A_DEMO          { 0x40e9, NewStage10ADemo }         // okajima/10a_demo.c
#define CHARA_S11_OBJS          { 0xe068, NewStage11Objects }       // GV_StrCode("コントロールＳ１１物") okajima/s11_objs.c
#define CHARA_11B_DEMO          { 0xd53c, NewStage11BDemo }         // okajima/11b_demo.c
#define CHARA_11G_DEMO          { 0x153e, NewStage11GDemo }         // okajima/11g_demo.c
#define CHARA_9FFD_2ND          { 0x9ffd, NewSecondAvailable }      // game/second.c
#define CHARA_2D0A_2ND          { 0x2d0a, NewSecond }               // game/second.c
#define CHARA_ABST              { 0x566f, NewAbstract }             // GV_StrCode("アブスト") onoda/abst/abst.c
#define CHARA_ABST_DEMO1        { 0x4974, NewAbstractDemo1 }        // GV_StrCode("アブストデモ１") onoda/abst/ab_demo1.c
#define CHARA_ABST_DEMO2        { 0x4975, NewAbstractDemo2 }        // GV_StrCode("アブストデモ２") onoda/abst/ab_demo2.c
#define CHARA_AIRSHOWER         { 0x05ef, ? }                       // GV_StrCode("エアシャワー") okajima/a_shower.c (PC-ONLY)
#define CHARA_ARRAY             { 0x2a90, ? }                       // takabe/gclarray.c
#define CHARA_ASIATOKUN         { 0x02c4, NewAsiatoKun }            // GV_StrCode("足跡君") enemy/asiato.c
#define CHARA_ASIOTOKUN         { 0x92bc, NewAsiotoKun }            // GV_StrCode("足音君") enemy/asioto.c
#define CHARA_AT                { 0x9988, NewArmsTechPresident }    // GV_StrCode("ＡＴ") onoda/s04b/at.c
#define CHARA_BELONG            { 0xf59e, NewBelong }               // GV_StrCode("付随物") chara/others/belong.c
#define CHARA_BLACKSMOKE        { 0x6b6c, ? }                       // GV_StrCode("黒煙") animal/liquid/b_smoke.c
#define CHARA_BLINKTEX          { 0x8185, NewBlinkTexture }         // GV_StrCode("点滅テクスチャ") okajima/blink_tx.c
#define CHARA_BLOODY_MERYL      { 0x1158, NewBloodyMeryl }          // GV_StrCode("血まみれメリル") okajima/meryl10/mel10.c
#define CHARA_BLOOD_POOL        { 0x4e95, NewBloodCl }              // GV_StrCode("血溜り") okajima/blood_cl.c
#define CHARA_BLOOD_POOL2       { 0x6a4c, NewBloodBl }              // GV_StrCode("血溜り２") okajima/blood_bl.c
#define CHARA_BLUR              { 0x9093, ? }                       // GV_StrCode("ブラー") ???
#define CHARA_BOXALL            { 0xf74b, NewAllItemBox }           // GV_StrCode("全部箱") chara/torture/boxall.c
#define CHARA_BREAK_OBJECT      { 0x32fc, NewBreakObject }          // GV_StrCode("破壊オブジェクト") takabe/breakobj.c
#define CHARA_BUTTONCHECK       { 0x6471, NewButtonCheckerSet }     // GV_StrCode("ボタンチェッカー") takabe/btn_chk.c
#define CHARA_BUBBLE            { 0x1a02, NewBubbleS }              // GV_StrCode("泡") okajima/bubble_s.c
#define CHARA_B_SELECT          { 0x93b6, NewBriefingSelect }       // onoda/brf/b_select.c
#define CHARA_C4WIRE            { 0x7eca, NewWire }                 // GV_StrCode("ワイヤ") onoda/s04b/wire.c
#define CHARA_CAMERA            { 0x6e90, NewCameraSet }            // GV_StrCode("カメラ") enemy/camera.c
#define CHARA_CAMERA2           { 0x56cc, NewCamera2Set }           // GV_StrCode("カメラ２") enemy/camera2.c
#define CHARA_CAMERAGUN         { 0xa9c5, NewGunCamera }            // GV_StrCode("カメラ付随ガン") okajima/guncame.c
#define CHARA_CAMERASHAKE       { 0x7bc2, NewCameraShake }          // GV_StrCode("カメラ揺らし") takabe/camshake.c
#define CHARA_CAPE              { 0xb99f, NewCape }                 // GV_StrCode("マント") onoda/s04b/cape.c
#define CHARA_CAT_IN            { 0x51c6, NewCutInCameraSet }       // GV_StrCode("カットインカメラ") takabe/cat_in.c
#define CHARA_CDCHANGE          { 0xf722, NewCdChange }             // GV_StrCode("ＣＤ交換") onoda/change/change.c
#define CHARA_CENSOR            { 0x43a0, NewIrSensor }             // GV_StrCode("赤外線センサー") takabe/ir_cens.c
#define CHARA_CHAIR             { 0x788d, NewChair }                // GV_StrCode("椅子") takabe/chair.c
#define CHARA_CINEMA            { 0x7a05, NewCinemaScreenSet }      // GV_StrCode("シネマスクリーン") takabe/cinema.c
#define CHARA_CLAYMORE          { 0x3c0c, NewScenarioJirai }        // GV_StrCode("クレイモア地雷") bullet/jirai.c
#define CHARA_COMMANDER         { 0xc6d7, NewCommander }            // GV_StrCode("コマンダー") enemy/command.c
#define CHARA_CONTAINER         { 0xcc45, NewDynamicContainer }     // GV_StrCode("コンテナ") okajima/valcan/dyncon.c
#define CHARA_COUNTDOWN         { 0x22c6, NewTimer }                // GV_StrCode("カウントダウン") enemy/timer.c
#define CHARA_COUNTDOWN2        { 0xeced, NewCountdownGcl }         // GV_StrCode("カウントダウンタイマー") --> menu/countdwn.c
#define CHARA_CRANE             { 0xa3fb, NewCrane }                // GV_StrCode("クレーン") okajima/crane.c
#define CHARA_CROW              { 0x8e60, NewCrow }                 // GV_StrCode("カラス") okajima/valcan/crow.c
#define CHARA_DEATHSPARK        { 0xbe79, NewDeathSpark }           // GV_StrCode("送別火花") okajima/death_sp.c
#define CHARA_DAMAGESMOKE       { 0x6a98, ? }                       // GV_StrCode("ダメージ煙") chara/rope/dsmoke.c (PC-ONLY)
#define CHARA_DAMAGESMOKE2      { 0x76bc, NewDamageSmoke2 }         // GV_StrCode("ダメージ煙２") chara/rope/dsmoke2.c
#define CHARA_DEMOCANCEL        { 0xb4e6, NewDemoCancel }           // GV_StrCode("デモキャンセル") game/cancel.c
#define CHARA_DEMODOLL          { 0xe97e, NewDemoDoll }             // GV_StrCode("デモ人形") animal/doll/doll.c
#define CHARA_DEMOSEL           { 0x3686, NewDemoSelect }           // GV_StrCode("デモ劇場") onoda/demosel/demosel.c
#define CHARA_DISPLAY           { 0x9f7d, ? }                       // chara/pocket/display/display.c
#define CHARA_DMYFLOOR          { 0x9d00, NewDummyFloor }           // GV_StrCode("落し穴") takabe/dummy_fl.c
#define CHARA_DMYWALL           { 0x58f0, NewDummyWall }            // GV_StrCode("塗り壁") takabe/dummy_wl.c
#define CHARA_DOG               { 0x6c0e, NewDog }                  // GV_StrCode("狼犬") okajima/dog/dog.c
#define CHARA_DOOR              { 0xb997, NewDoor }                 // GV_StrCode("ドア") thing/door.c
#define CHARA_DOOR2             { 0x73f8, NewDoor2 }                // GV_StrCode("ドア２") takabe/door2.c
#define CHARA_DRUMCAN           { 0xb58d, NewDrum }                 // GV_StrCode("ドラム缶") takabe/drum.c
#define CHARA_DRUMCAN2          { 0x4be8, NewDrum2 }                // GV_StrCode("ドラム缶２") takabe/drum2.c
#define CHARA_DUCTMOUSE         { 0x3303, NewDuctMouse }            // okajima/ductmous.c
#define CHARA_DYNFLOOR          { 0xaf6c, NewDynamicFloorSet }      // GV_StrCode("透明床") takabe/dymc_flr.c
#define CHARA_DYNWALL           { 0xb103, NewDynamicWallSet }       // GV_StrCode("透明壁") takabe/dymc_seg.c
#define CHARA_ED_TELOP          { 0xe75a, NewEndingTelop }          // GV_StrCode("エンディングテロップ") takabe/ed_telop.c
#define CHARA_ELECDAMAGE        { 0x107c, NewElectricDamage }       // GV_StrCode("電流床ダメージ") takabe/elc_damg.c
#define CHARA_ELECFLOOR         { 0xaef2, NewElectricFloor }        // GV_StrCode("電廊") takabe/elc_flr.c
#define CHARA_ELEVATOR          { 0x2abc, NewElevator }             // GV_StrCode("エレベータ") takabe/elevator.c
#define CHARA_ELEVCROW          { 0x9ab9, NewElevatorCrow }         // GV_StrCode("エレベーターのカラス") okajima/valcan/ele_crow.c
#define CHARA_ELEVPANEL         { 0xe253, NewElevatorPanel }        // GV_StrCode("エレベーターパネル") game/evpanel.c
#define CHARA_EMITTER           { 0x32e5, NewEmitter }              // GV_StrCode("ジン発光") thing/emitter.c
#define CHARA_EMITTER2          { 0xa9dd, ? }                       // GV_StrCode("ジン発光２") thing/emitter2.c (PC-ONLY)
#define CHARA_ENDINGROLL        { 0xb789, NewEndingRoll }           // GV_StrCode("エンディングロール") takabe/ending2.c
#define CHARA_ENV_SOUND         { 0x3f9a, NewEnvironmentSoundSet }  // GV_StrCode("環境音") takabe/env_snd.c
#define CHARA_ENV_TEST          { 0x76fe, ? }                       // GV_StrCode("環境マッピングテスト") takabe/env_test.c (PC-ONLY)
#define CHARA_FADEIO            { 0xa12e, NewFadeInOutSet }         // GV_StrCode("フェードイン・アウト") takabe/fadeio.c
#define CHARA_FALLSPLASH        { 0xc73e, NewFallSplash }           // GV_StrCode("滝しぶき") okajima/fall_spl.c
#define CHARA_FEWDAMAGE         { 0x5d64, NewFewDamageSet }         // takabe/o2_damge.c
#define CHARA_FINDTRAP          { 0x118c, NewFindTrap }             // GV_StrCode("発見トラップ") takabe/findtrap.c
#define CHARA_FOG               { 0xd6fb, NewFog }                  // GV_StrCode("黒フォグ") takabe/fog.c
#define CHARA_FONTTEXT          { 0x84e1, NewFontText }             // chara/others/fonttext.c
#define CHARA_MOTIONSE          { 0x0fad, NewMotionSoundEffect }    // chara/others/motse.c
#define CHARA_FURNACE           { 0xadd8, NewFurnace }              // GV_StrCode("溶鉱炉") takabe/furnace.c
#define CHARA_GASDAMAGE         { 0x8d5a, NewGasDamage }            // GV_StrCode("ガスダメージ") takabe/gasdamge.c
#define CHARA_GASEFFECT         { 0x5a50, NewGasEffectSet }         // GV_StrCode("ガス効果") takabe/gas_efct.c
#define CHARA_JEEP_EMY          { 0x2477, NewJeepEnemy }            // takabe/jeep_emy/jeep_emy.c
#define CHARA_GHOST             { 0xccd3, ? }                       // GV_StrCode("ゴースト") ??? (PC-ONLY)
#define CHARA_GLASS             { 0x8e70, NewGlassSet }             // GV_StrCode("ガラス") takabe/glass.c
#define CHARA_GOAL              { 0xdb1f, ? }                       // GV_StrCode("ゴール") koba/vr/goal.c
#define CHARA_GODZCOM           { 0x9eb7, ? }                       // GV_StrCode("ゴジラコマンダ") animal/godzila/godzcom.c
#define CHARA_GODZILA           { 0xcb1f, ? }                       // GV_StrCode("ゴジラ") animal/godzila/godzila.c
#define CHARA_GRD_CAM           { 0x5f5a, ? }                       // GV_StrCode("監視カメラ主観") thing/grd_cam.c (PC-ONLY)
#define CHARA_BG_HEX            { 0xcbeb, ? }                       // okajima/photo/bg_hex.c (PC-ONLY)
#define CHARA_BG_HEX_S          { 0x0d9b, ? }                       // okajima/photo/bg_hex_s.c
#define CHARA_HIYOKO            { 0x42e4, NewHiyokoGcl }            // GV_StrCode("ヒヨコ星") okajima/hiyoko.c
#define CHARA_INTRUDECAM        { 0xdd8b, NewIntrudeCamera }        // GV_StrCode("イントルードカメラ") chara/others/intr_cam.c
#define CHARA_ITEM              { 0x8767, NewItem }                 // GV_StrCode("アイテム") game/item.c
#define CHARA_JEEPSCROLL        { 0x6a48, NewJeepScroll }           // GV_StrCode("ジープスクロール") takabe/jeep_srl.c
#define CHARA_JEEPDRUM          { 0xa27e, NewJeepDrum }             // GV_StrCode("ジープ戦ドラム") takabe/jeep/jdrum.c
#define CHARA_JIMAKUDISP        { 0xb757, NewJimakuDisplay }        // GV_StrCode("字幕表示") takabe/ed_telop.c
#define CHARA_JOHNNY            { 0x1ef9, NewJohnny }               // GV_StrCode("ジョニー") chara/torture/johnny.c
#define CHARA_JPEG              { 0x81c7, NewJpeg }                 // GV_StrCode("ＪＰＥＧ") onoda/camera/camera.c
#define CHARA_JPEGCAMERA        { 0x4f02, ? }                       // GV_StrCode("ＪＰＥＧカメラ")
#define CHARA_KEY_ITEM          { 0xc6ac, NewKeyItem }              // okajima/key_item.c
#define CHARA_KIKENKUN          { 0x52bf, NewKikenKun }             // GV_StrCode("危険君") enemy/kiken.c
#define CHARA_A6F6              { 0xa6f6, ? }                       // --> kmdarutl.c
#define CHARA_LANDING           { 0x8b1a, NewLanding }              // chara/rope/landing.c
#define CHARA_LIFEUP            { 0x711f, NewLifeUp }               // GV_StrCode("ライフ増加") takabe/life_up.c
#define CHARA_LIFT              { 0x425f, NewLift }                 // GV_StrCode("リフト") takabe/lift.c
#define CHARA_LIFT2             { 0x921b, ? }                       // GV_StrCode("リフト２") takabe/lift2.c (PC-ONLY)
#define CHARA_LIQUID            { 0x7bf2, ? }                       // GV_StrCode("リキッド") animal/liquid/liquid.c
#define CHARA_AB_CH             { 0xcf72, NewAbstractChange }       // onoda/abst/ab_ch.c
#define CHARA_LOAD_DATA         { 0x53c7, NewLoadData }             // GV_StrCode("ロードデータ") menu/mload.c
#define CHARA_M1E1              { 0x9d71, NewM1E1 }                 // kojo/m1e1.c
#define CHARA_M1E1CAME          { 0xd5ec, NewM1E1Camera }           // kojo/m1e1came.c
#define CHARA_DOLL2             { 0xe448, ? }                       // takabe/doll2.c
#define CHARA_MEILINGHAIR       { 0x450f, ? }                       // GV_StrCode("メイリン髪") chara/others/hair_m.c
#define CHARA_MEMPSY            { 0xaf72, NewMemoryPsycho }         // chara/psyco/mempsy.c
#define CHARA_MERYL3            { 0xc755, NewMeryl3 }               // animal/meryl3/meryl3.c
#define CHARA_MERYL7            { 0x5078, NewMeryl7 }               // enemy/meryl7.c
#define CHARA_MERYL72           { 0xe271, NewMeryl72 }              // animal/meryl72/meryl72.c
#define CHARA_MGREX             { 0x4754, NewMGRex }                // GV_StrCode("メタルギアREX") kojo/mgrex.c
#define CHARA_MG_DEMO1          { 0x954b, NewMGDemo1 }              // takabe/mg_demo1.c
#define CHARA_MI24HIND          { 0x1787, NewHindBoss }             // kojo/hind.c
#define CHARA_MINENE            { 0xb30a, ? }                       // enemy/minene.c
#define CHARA_MIRROR            { 0xc218, NewMirror }               // takabe/mirror.c
#define CHARA_SAFETY            { 0xa2b5, NewSafetyCheck }          // safety.c
#define CHARA_MODELDOT          { 0x7acf, ? }                       // GV_StrCode("モデルドット") okajima/photo/model_dt.c (PC-ONLY)
#define CHARA_MONITOR1          { 0x6d78, NewMonitor1 }             // GV_StrCode("モニタ１") takabe/monitor1.c
#define CHARA_MOSAIC            { 0x0065, NewMosaicSet }            // GV_StrCode("モザイク") takabe/mosaic.c
#define CHARA_MOUSE             { 0xd4a5, NewMouse }                // GV_StrCode("ネズミ") okajima/mouse.c
#define CHARA_MOVIE             { 0x3453, NewMovieGCL }             // GV_StrCode("ムービー") game/movie.c
#define CHARA_5345_MOVIE        { 0x5345, ? }                       // --> game/movie.c
#define CHARA_MYSTERYDOOR       { 0xb98c, ? }                       // GV_StrCode("ミステリードア") enemy/m_door.c
#define CHARA_MYSTERYHEI        { 0x173c, ? }                       // GV_StrCode("ミステリー兵") enemy/mystery.c
#define CHARA_D3C0              { 0xd3c0, NewPocketEntry }          // chara/pocket/entry.c
#define CHARA_NAOMIHAIR         { 0xf002, ? }                       // GV_StrCode("ナオミ髪") chara/others/hair_n.c
#define CHARA_NINJA             { 0x30ba, NewNinjaBoss }            // GV_StrCode("忍者") animal/ninja/ninja.c
#define CHARA_OBJECT            { 0x4811, NewMovingObject }         // GV_StrCode("移動物") enemy/object.c
#define CHARA_OPEN              { 0xcf79, NewOpen }                 // GV_StrCode("タイトル") onoda/open/open.c
#define CHARA_OPENA             { 0x3ac3, ? }                       // onoda/opena/opena.c
#define CHARA_OPENP             { 0xcfef, ? }                       // onoda/openp/openp.c
#define CHARA_OPT               { 0x976c, NewOption }               // onoda/option/opt.c
#define CHARA_OPTA              { 0x8d31, ? }                       // onoda/optiona/opta.c
#define CHARA_OPTP              { 0xb916, ? }                       // onoda/optionp/optp.c
#define CHARA_PADCONTROL        { 0xcbf8, NewPadControl }           // GV_StrCode("パッドコントロール") game/pad.c
#define CHARA_PADDEMO           { 0x3ed7, NewPadDemo }              // GV_StrCode("パッドデモ") takabe/pad_demo.c
#define CHARA_PADDEMO2          { 0x720d, ? }                       // GV_StrCode("パッドデモ２") nobu/vr_demo/paddemo2.c
#define CHARA_PADVIBRATE        { 0xfed1, NewPadVibrationGcl }      // GV_StrCode("パッド振動") game/vibrate.c
#define CHARA_PANEL             { 0x20f2, NewPanel }                // GV_StrCode("パネル") takabe/panel.c
#define CHARA_PANEL2            { 0xdd95, NewPanel2 }               // GV_StrCode("パネル２") takabe/panel2.c
#define CHARA_PAPER             { 0x5f02, NewPaper }                // GV_StrCode("書類") takabe/paper.c
#define CHARA_PATOLAMP          { 0x30ce, NewPatrolLamp }           // GV_StrCode("パトランプ") okajima/pato_lmp.c
#define CHARA_PDA_FDB6          { 0xfdb6, NewPocketCheck }          // menu/pocket.c
#define CHARA_PDA_8FDC          { 0x8fdc, ? }                       // --> menu/pocket.c
#define CHARA_PDA_6414          { 0x6414, NewPocketDownload }       // --> menu/pocket.c
#define CHARA_AA13              { 0xaa13, NewPocketTask }           // --> menu/pocket.c
#define CHARA_CF00              { 0xcf00, NewPocketTaskSync }       // --> menu/pocket.c
#define CHARA_PERAPICT          { 0x10ff, ? }                       // GV_StrCode("ぺら絵") chara/others/perapict.c
#define CHARA_PHOTOSEL          { 0xedeb, ? }                       // chara/photosel/photosel.c
#define CHARA_SCN_ANIM          { 0x8427, ? }                       // okajima/scn_anim.c
#define CHARA_BG_SP             { 0x17f5, ? }                       // okajima/photo/bg_sp.c (PC-ONLY)
#define CHARA_BG_STAGE          { 0x1fa5, ? }                       // okajima/photo/bg_stage.c
#define CHARA_BG_ST1            { 0xb032, ? }                       // okajima/photo/bg_st1.c
#define CHARA_BG_ST2            { 0xb033, ? }                       // okajima/photo/bg_st2.c (PC-ONLY)
#define CHARA_BG_SP_CM          { 0xb7ae, ? }                       // okajima/photo/bg_sp_cm.c (PC-ONLY)
#define CHARA_BG_SP_ST          { 0xbc76, ? }                       // okajima/photo/bg_sp_st.c (PC-ONLY)
#define CHARA_PK_GATE           { 0x9c6c, NewParkingGate }          // GV_StrCode("駐車場ゲート") takabe/pk_gate.c
#define CHARA_PK_JEEP           { 0xb47a, NewParkingJeep }          // GV_StrCode("駐車ジープ") takabe/pjeep.c
#define CHARA_PLASMA            { 0x9bc2, NewPlasmaGcl }            // GV_StrCode("プラズマ") okajima/plasma.c
#define CHARA_FLR_SPA           { 0xfc0b, NewFloorSpark }           // GV_StrCode("床タイプスパーク") okajima/flr_spa.c
#define CHARA_3AD2              { 0x3ad2, NewPocketBackground }     // chara/pocket/pkt_back.c
#define CHARA_BG_HEX_P          { 0xcc89, ? }                       // okajima/photo/bg_hex_p.c (PC-ONLY)
#define CHARA_PREOPE            { 0x6d1b, NewPreviousOperation }    // onoda/preope/preope.c
#define CHARA_PRISONNINJA       { 0xd8dd, NewPrisonNinja }          // GV_StrCode("独房忍者") chara/torture/ninja.c
#define CHARA_PRISONOTACON      { 0xbf66, NewPrisonOtacon }         // GV_StrCode("独房オタコン") chara/torture/otacom.c
#define CHARA_PRISONSNAKE       { 0xa404, NewPrisonSnake }          // GV_StrCode("独房スネーク") chara/torture/sne_03c.c
#define CHARA_PRISONSNAKE2      { 0x27a2, NewPrisonSnake2 }         // GV_StrCode("独房スネーク２") chara/torture/sne_03c.c
#define CHARA_PSYCHOMANTIS      { 0xa76f, NewPsychoMantis }         // GV_StrCode("サイコマンティス") chara/psyco/psyco.c
#define CHARA_PSYCHOMERYL       { 0xf4b0, NewPsychoMeryl }          // GV_StrCode("サイコメリル") chara/meryl07b/meryl07b.c
#define CHARA_PSYOBJ            { 0x710d, NewPsychoObject }         // GV_StrCode("サイコ物体") chara/psyco/psyobj.c
#define CHARA_PUTHZD            { 0x91aa, NewPutHazard }            // takabe/puthzd.c
#define CHARA_PILOTLAMP         { 0x169c, NewPilotLamp }            // GV_StrCode("パイロットランプ") okajima/p_lamp.c
#define CHARA_RADARPOINT        { 0x5147, NewPoint }                // GV_StrCode("レーダーポイント") game/point.c
#define CHARA_ITEM_DOT          { 0x917b, NewItemDot }              // okajima/item_dot.c
#define CHARA_RANKING           { 0x04f2, NewRanking }              // GV_StrCode("ランキング") onoda/rank/rank.c
#define CHARA_RASEN             { 0x5fd9, NewRasen2 }               // GV_StrCode("螺旋階段") takabe/rasen.c
#define CHARA_RASEN_EL          { 0xaa21, NewRasenElevator }        // GV_StrCode("螺旋階段エレベータ") takabe/rasen_el.c
#define CHARA_REDALERT          { 0xe397, NewRedAlert }             // GV_StrCode("レッドアラート") okajima/red_alrt.c
#define CHARA_REVOLVER04        { 0x05af, NewOcelotBoss }           // GV_StrCode("ボス") onoda/s04b/revolver.c
#define CHARA_RSURFACE          { 0x81ea, NewRippleSurface }        // takabe/rsurface.c
#define CHARA_RIPPLES           { 0x63aa, NewRipples }              // takabe/ripples.c
#define CHARA_ROPE              { 0xbda8, NewRope }                 // --> chara/rope/rope.c
#define CHARA_PIPE              { 0xc35f, NewPipe }                 // chara/rope/pipe.c
#define CHARA_11E9_HIND         { 0x11e9, NewHind }                 // chara/hind/hind.c
#define CHARA_HIND2             { 0xb959, NewHind2 }                // chara/hind2/hind2.c
#define CHARA_SAVE_DATA         { 0x9302, NewSaveData }             // GV_StrCode("セーブデータ") menu/mload.c
#define CHARA_SCN_BOMB          { 0x600d, ? }                       // okajima/scn_bomb.c (PC-ONLY)
#define CHARA_SCN_MARK          { 0xee63, NewScnHeadMark }          // okajima/scn_mark.c
#define CHARA_SEARCHLIGHT       { 0xf50f, NewSearchlight }          // GV_StrCode("サーチライト") enemy/searchli.c
#define CHARA_SHAKEMODEL        { 0xba52, NewShakeModelSet }        // takabe/shakemdl.c
#define CHARA_SHUTTER           { 0x03d9, NewShutter }              // GV_StrCode("シャッター") takabe/shuter.c
#define CHARA_SMOKE             { 0x170c, NewSmoke }                // GV_StrCode("煙") enemy/smoke.c
#define CHARA_SNAKE             { 0x21ca, NewSnake }                // GV_StrCode("スネーク") chara/snake/sna_init.c
#define CHARA_SNAKE18           { 0x760e, NewSnake18 }              // GV_StrCode("スネーク１８") animal/snake18/snake18.c
#define CHARA_SNAKEWARP         { 0x672e, ? }                       // GV_StrCode("スネークワープ") enemy/snwarp.c
#define CHARA_BUB_D_SN          { 0xc0fe, NewBubbleDSn }            // okajima/bub_d_sn.c
#define CHARA_SNE17A            { 0xa791, ? }                       // chara/sne17a/sne17a.c (PC-ONLY)
#define CHARA_SNEBREATH         { 0x4170, NewSnakeBreath }          // GV_StrCode("スネーク息") chara/snake/breath.c
#define CHARA_SNOW              { 0x18e3, NewSnow }                 // GV_StrCode("雪") thing/snow.c
#define CHARA_SNOWSTORM         { 0xa6f5, NewSnowStorm }            // GV_StrCode("雪嵐") kojo/sstorm.c
#define CHARA_SNOWAREA          { 0x901e, NewSnowAreaSet }          // okajima/snowarea.c
#define CHARA_SOUNDTEST         { 0x4efc, NewSoundTest }            // GV_StrCode("サウンドテスト") game/sndtst.c
#define CHARA_SPECIALMOVIE      { 0xfaa8, ? }                       // GV_StrCode("スペシャルムービー") chara/movie/movie.c
#define CHARA_SPHERE            { 0x73ea, NewSphere }               // GV_StrCode("天球") thing/sphere.c
#define CHARA_SPHERE2           { 0xbee1, NewSphere2 }              // GV_StrCode("天球２") thing/sphere2.c
#define CHARA_STAGESELECT       { 0xd2f6, NewSelect }               // GV_StrCode("ステージセレクト") game/select.c
#define CHARA_SMKTRGT           { 0x175b, NewSmokeTarget }          // okajima/smktrgt.c
#define CHARA_TELOP             { 0x7ff7, NewTelopSet }             // GV_StrCode("テロップ") takabe/telop.c
#define CHARA_TEXANIME          { 0xdcac, ? }                       // GV_StrCode("テクスチャアニメ") enemy/texanime.c (PC-ONLY)
#define CHARA_TEXSCROLL         { 0x6865, NewTexScroll }            // GV_StrCode("テクスチャスクロール") takabe/tex_scrl.c
#define CHARA_TEXTURE           { 0x1ad3, NewTextureLamp }          // GV_StrCode("テクスチャ") game/lamp.c
#define CHARA_TOBCNT            { 0xaefb, NewToBeContinued }        // game/tobcnt.c
#define CHARA_TORTURE           { 0xe608, NewTorture }              // GV_StrCode("拷問スネーク") chara/torture/torture.c
#define CHARA_TRUCKTRAP         { 0xcb3a, NewTruckTrap }            // GV_StrCode("トラック移動トラップ") takabe/tracktrp.c
#define CHARA_TR_BED            { 0x2a21, NewTortureBed }           // GV_StrCode("拷問台") chara/torture/bed.c
#define CHARA_TR_OCELOT         { 0x050c, NewTortureOcelot }        // GV_StrCode("拷問オセロット") chara/torture/revolver.c
#define CHARA_UJI               { 0xf5c5, NewUji }                  // GV_StrCode("蛆虫") okajima/uji.c
#define CHARA_VALCAN            { 0x9ff5, NewVulcan }               // GV_StrCode("バルカン") okajima/valcan/valcan.c
#define CHARA_VIBEDITOR         { 0x6c66, NewVibrationEditor }      // takabe/vib_edit.c
#define CHARA_VMODEL            { 0x0a02, ? }                       // GV_StrCode("モデル") thing/vmodel.c (PC-ONLY)
#define CHARA_VOICESYS          { 0x0dc9, NewVoiceSystem }          // GV_StrCode("音声制御") takabe/voicesys.c
#define CHARA_VR                { 0xed86, ? }                       // GV_StrCode("ＶＲ") koba/vr/vr.c
#define CHARA_VR2               { 0x30c8, ? }                       // GV_StrCode("ＶＲ２") koba/vr/vr2.c
#define CHARA_VRBG              { 0xd07f, ? }                       // GV_StrCode("ＶＲ背景") koba/vr/backgrnd.c
#define CHARA_VRBG2             { 0x1454, ? }                       // GV_StrCode("ＶＲ背景２") koba/vr/bg2.c
#define CHARA_VRBG3             { 0x1455, ? }                       // GV_StrCode("ＶＲ背景３") koba/vr/bg3.c
#define CHARA_VRBOX             { 0xdf0f, ? }                       // GV_StrCode("ＶＲＢＯＸ") koba/vr/vrbox.c
#define CHARA_VRBOX2            { 0x548e, ? }                       // GV_StrCode("ＶＲＢＯＸ２") koba/vr/vrbox2.c
#define CHARA_VRBOX3            { 0x548f, ? }                       // GV_StrCode("ＶＲＢＯＸ３") koba/vr/vrbox2.c
#define CHARA_VRBOX4            { 0x5490, ? }                       // GV_StrCode("ＶＲＢＯＸ４") koba/vr/vrbox.c
#define CHARA_VRCLEAR           { 0x4deb, ? }                       // GV_StrCode("ＶＲクリア") koba/vr/vrclear.c
#define CHARA_VRCLEAR2          { 0xc249, ? }                       // GV_StrCode("ＶＲクリア２") koba/vr/vrclear2.c
#define CHARA_VRCLEAR3          { 0xc24a, ? }                       // GV_StrCode("ＶＲクリア３") koba/vr/vrclear3.c (PC-ONLY)
#define CHARA_VRCLUTER          { 0xb95f, ? }                       // koba/vr/cluter.c (PC-ONLY)
#define CHARA_VRDEMO            { 0x8a46, ? }                       // GV_StrCode("ＶＲデモ") koba/demo/demomngr.c
#define CHARA_VRGLASS           { 0x49d2, ? }                       // GV_StrCode("ＶＲガラス") koba/vr/vrglass.c
#define CHARA_VRRESET           { 0x03bf, ? }                       // GV_StrCode("ＶＲリセット") (PC-ONLY)
#define CHARA_VRSPARK           { 0x0c09, ? }                       // koba/vr/vrspark.c
#define CHARA_VRTITLE           { 0x5667, ? }                       // GV_StrCode("ＶＲタイトル") chara/vrtitle/vrtitle.c
#define CHARA_VRWINDOW          { 0xd44e, NewVrWindow }             // GV_StrCode("ＶＲウィンドウ") koba/vr/vrwindow.c
#define CHARA_VRWINMNGR         { 0x3d26, ? }                       // GV_StrCode("ＶＲマネージャ") koba/vr_slct/winmngr.c
#define CHARA_VR_PAUSEMENU      { 0xa5dc, ? }                       // GV_StrCode("ＶＲポーズメニュー") koba/vr/pausmenu.c
#define CHARA_VR_SNAKE          { 0xb162, ? }                       // okajima/snake_e1.c
#define CHARA_WAKE              { 0x41a3, NewWake }                 // GV_StrCode("覚醒スネーク") chara/wake/wake.c
#define CHARA_WALL              { 0xec77, NewWallGcl }              // GV_StrCode("障害物") enemy/wall.c
#define CHARA_PUT_OBJECT        { 0xf4c3, NewPutObject }            // takabe/put_obj.c
#define CHARA_WALLSPARK         { 0x2b24, NewWallSpark }            // GV_StrCode("壁スパーク") okajima/wall_spa.c
#define CHARA_WATCHER           { 0x6e9a, NewSnakeWatcher }         // GV_StrCode("巡回兵") enemy/watcher.c
#define CHARA_WATEREFFECT       { 0x96b5, ? }                       // GV_StrCode("水エフェクト") takabe/water.c (PC-ONLY)
#define CHARA_WSURFACE          { 0xeea7, NewWaterSurface }         // takabe/wsurface.c
#define CHARA_WOLF              { 0x962c, NewWolf2 }                // GV_StrCode("ウルフ") okajima/wolf/wolf2.c
#define CHARA_WT_AREA           { 0xdba3, NewWaterArea }            // GV_StrCode("水領域") takabe/wt_area.c
#define CHARA_WT_AREA2          { 0xa480, NewWaterArea2 }           // GV_StrCode("水領域２") takabe/wt_area2.c
#define CHARA_WT_OBJ            { 0x69ad, ? }                       // takabe/wt_obj.c (PC-ONLY)
#define CHARA_WT_VIEW           { 0x8e45, NewWaterViewSet }         // GV_StrCode("水中主観") takabe/wt_view.c
#define CHARA_ZAKO              { 0xed87, NewZako }                 // GV_StrCode("ざこ") animal/zako/zako.c
#define CHARA_ZAKO10            { 0x31e3, NewZako10 }               // GV_StrCode("ざこ１０") animal/zako10/zako10.c
#define CHARA_ZAKO10COM         { 0x8e64, NewZako10Commander }      // GV_StrCode("ざこ１０コマンダー") animal/zako10/zk10com.c
#define CHARA_ZAKO11A           { 0xa608, NewZako11A }              // GV_StrCode("ざこ１１ａ") animal/zako11a/zako11a.c
#define CHARA_ZAKO11ACOM        { 0x5efa, NewZako11ACommander }     // GV_StrCode("ざこ１１ａコマンダー") animal/zako11a/zk11acom.c
#define CHARA_ZAKO11E           { 0xa60c, NewZako11E }              // GV_StrCode("ざこ１１ｅ") animal/zako11e/zako11e.c
#define CHARA_ZAKO11ECOM        { 0x5f0a, NewZako11ECommander }     // GV_StrCode("ざこ１１ｅコマンダー") animal/zako11e/zk11ecom.c
#define CHARA_ZAKO11F           { 0xa60d, NewZako11F }              // GV_StrCode("ざこ１１ｆ") animal/zako11f/zako11f.c
#define CHARA_ZAKO11FCOM        { 0x5f0e, NewZako11FCommander }     // GV_StrCode("ざこ１１ｆコマンダー") animal/zako11f/zk11fcom.c
#define CHARA_ZAKO14            { 0x31e7, NewZako14 }               // GV_StrCode("ざこ１４") animal/zako14/zako14.c
#define CHARA_ZAKO14COM         { 0x8e74, NewZako14Commander }      // GV_StrCode("ざこ１４コマンダー") animal/zako14/zk14com.c
#define CHARA_ZAKO19            { 0x31ec, NewZako19 }               // GV_StrCode("ざこ１９") animal/zako19/zako19.c
#define CHARA_ZAKO19COM         { 0x8e88, NewZako19Commander }      // GV_StrCode("ざこ１９コマンダー") animal/zako19/zk19com.c
#define CHARA_ZAKOCOM           { 0x7cf7, NewZakoCommander }        // GV_StrCode("ざこコマンダー") animal/zako/zakocom.c
#define CHARA_NINJAPLAY         { 0xb8d4, ? }                       // chara/njaplay/njaplay.c
#define CHARA_NOBU_WINMNGR      { 0xae06, ? }                       // nobu/vr_slct/winmngr.c
#define CHARA_LOADREP           { 0xc8ca, ? }                       // nobu/vr/loadrep.c
#define CHARA_SAVEMANAGER       { 0xc5b7, ? }                       // nobu/vr_save/savemngr.c
#define CHARA_PLAYDEMO          { 0x3f9d, ? }                       // nobu/vr_demo/playdemo.c (PC-ONLY)
#define CHARA_REC_DEMO          { 0xf364, ? }                       // nobu/vr_demo/recdemo.c (PC-ONLY)
#define CHARA_VR_CHECK          { 0x26bc, ? }                       // nobu/vr_slct/vr_check.c
#define CHARA_PRESENT           { 0xaf75, ? }                       // nobu/present/present.c (PC-ONLY)
#define CHARA_3D78              { 0x3d78, ? }                       // (PSX-ONLY)

/*--- Polygon Demo Charas ---*/
#define DEMO_EXPLOSION          { 0x0001, NewBlast }                // bullet/blast.c
#define DEMO_SMOKE              { 0x0002, AN_Smoke }                // --> anime/animconv/anime.c
#define DEMO_FADEIN             { 0x0003, NewFadeInOut }            // takabe/fadeio.c
#define DEMO_FADEOUT            { 0x0004, NewFadeInOut }            // takabe/fadeio.c
#define DEMO_TEXT               { 0x0005, NewTelop }                // takabe/telop.c
#define DEMO_SURPRISEDMARK      { 0x0006, ? }                       // --> anime/animconv/anime.c (PC-ONLY)
#define DEMO_QUESTIONMARK       { 0x0007, ? }                       // --> anime/animconv/anime.c (PC-ONLY)
#define DEMO_SLEEPMARK          { 0x0008, ? }                       // --> anime/animconv/anime.c (PC-ONLY)
#define DEMO_BLOOD              { 0x0009, NewBlood }                // okajima/blood.c
#define DEMO_BLOOD2             { 0x000a, NewSplash }               // okajima/splash.c
#define DEMO_BULLET             { 0x000b, NewBulletEx }             // okajima/bullet.c
#define DEMO_MISSILESMOKE       { 0x000c, AN_MissileSmoke }         // --> anime/animconv/anime.c
#define DEMO_BLOODCIRCLE        { 0x000d, NewKetchap_s }            // okajima/d_bloods.c
#define DEMO_BREATH             { 0x000e, AN_Breath }               // --> anime/animconv/anime.c
#define DEMO_SHADOW             { 0x000f, NewDemoKage }             // enemy/demokage.c
#define DEMO_FOOTPRINTS         { 0x0010, NewDemoAsiato }           // enemy/demoasi.c
#define DEMO_NINJAEYE           { 0x0011, AN_NinjaEye }             // --> anime/animconv/anime.c
#define DEMO_BUBBLE             { 0x0012, NewBubbleT }              // okajima/bubble_t.c
#define DEMO_BUBBLE2            { 0x0013, NewBubbleP }              // okajima/bubble_p.c
#define DEMO_SCOPE              { 0x0014, NewScope }                // equip/scope.c
#define DEMO_DARKVISIBLEGOGGLE  { 0x0015, NewGoggle }               // takabe/goggle.c
#define DEMO_DARKVISIBLEGOGGLE2 { 0x0016, NewGoggleSight }          // equip/gglsight.c
#define DEMO_IRRAYSGOGGLE       { 0x0017, NewGoggleIr }             // takabe/goggleir.c
#define DEMO_IRRAYSGOGGLE2      { 0x0018, NewGoggleSight }          // equip/gglsight.c
#define DEMO_GUNSMOKE           { 0x0019, ? }                       // --> anime/animconv/anime.c (PC-ONLY)
#define DEMO_OPTICSCAMOUFLAGE   { 0x001a, NewKogaku2 }              // equip/kogaku2.c
#define DEMO_OPTICSCAMOUFLAGE2  { 0x001b, NewKogaku3 }              // equip/kogaku2.c
#define DEMO_ENVIRONMENTMAPPING { 0x001c, NewEnvironmentMap }       // takabe/envmap3.c
#define DEMO_PLASMA             { 0x001d, NewPlasma }               // okajima/plasma.c
#define DEMO_WINDCIRCLE         { 0x001e, NewWindCircle }           // takabe/windcrcl.c
#define DEMO_SEPIA              { 0x001f, NewSepia }                // takabe/sepia.c
#define DEMO_METALGEARLASER     { 0x0020, NewMGRexLaser }           // kojo/mgrexlzr.c
#define DEMO_UNSHAPEVIEW        { 0x0021, NewFocusView }            // takabe/focus.c
#define DEMO_GUSMASK            { 0x0022, ? }                       // equip/gmsight.c
#define DEMO_URINATIONCIRCLE    { 0x0023, NewKetchap_s }            // okajima/d_bloods.c
#define DEMO_PLASMA2            { 0x0024, NewPlasma2 }              // okajima/plasma.c
#define DEMO_BLUR               { 0x0025, NewBlurSet }              // okajima/blur.c
#define DEMO_STEAMSMOKE         { 0x0026, ? }                       // --> anime/animconv/anime.c (PC-ONLY)
#define DEMO_STEAMSMOKE2        { 0x0027, ? }                       // --> anime/animconv/anime.c
#define DEMO_MONOTONE           { 0x0028, NewMonotone }             // takabe/sepia.c
#define DEMO_RIFLESIGHT         { 0x0029, ? }                       // weapon/rfsight.c (PC-ONLY)
#define DEMO_BLACKSMOKE         { 0x002a, AN_BlackSmoke }           // --> anime/animconv/anime.c
#define DEMO_URINATIONCIRCLE2   { 0x002b, NewKetchap_s }            // okajima/d_bloods.c
#define DEMO_SIGHT              { 0x002c, ? }                       // thing/sight.c (PC-ONLY)
#define DEMO_NINJASWORD         { 0x002d, NewDemoKatana }           // enemy/katana.c
#define DEMO_SUBMARINEROOM      { 0x002e, NewSubRoom }              // okajima/sub_room.c
#define DEMO_BLACKSMOKE2        { 0x002f, AN_BlackSmoke2 }          // --> anime/animconv/anime.c
#define DEMO_BLASTLINE          { 0x0030, NewBlastLine }            // okajima/blst_ln.c
#define DEMO_SMOKELINE          { 0x0031, NewSmokeLine }            // okajima/smke_ln.c
#define DEMO_SHELLSMOKE         { 0x0032, NewM1E1Smoke }            // kojo/m1e1smke.c
#define DEMO_CATERPILLERSMOKE   { 0x0033, AN_CaterpillerSmoke2 }    // --> anime/animconv/anime.c
#define DEMO_CROWEYE            { 0x0034, ? }                       // --> anime/animconv/anime.c (PC-ONLY)
#define DEMO_OCEROTTEBULLETFIRE { 0x0035, AN_RevolverFlash }        // --> anime/animconv/anime.c
#define DEMO_OCEROTTEBULLETSMOKE { 0x0036, AN_RevolverSmoke }       // --> anime/animconv/anime.c
#define DEMO_ENVIRONMENTLIGHT   { 0x0037, NewEnvironmentLight }     // okajima/red_alrt.c
#define DEMO_ENVIRONMENTLIGHT2  { 0x0038, NewEnvironmentLight2 }    // okajima/red_alrt.c
#define DEMO_CRASHSMOKE         { 0x0039, NewCrashSmoke }           // okajima/crsh_smk.c
#define DEMO_CELOFAN            { 0x003a, ? }                       // kojo/celofan.c (PC-ONLY)
#define DEMO_INVERSLIGHT        { 0x003b, NewInverseLight }         // kojo/inverlt.c
#define DEMO_SPACK              { 0x003c, NewSpark2 }               // takabe/spark2.c
#define DEMO_SPACK2             { 0x003d, NewSpark }                // okajima/spark.c
#define DEMO_STEAMEXPLOSION     { 0x003e, AN_Blast_high2 }          // --> anime/animconv/anime.c
#define DEMO_INVERSLIGHT2       { 0x003f, NewInverseLight2 }        // kojo/inverlt2.c
#define DEMO_CELOFAN2           { 0x0040, ? }                       // kojo/celofan2.c (PC-ONLY)
#define DEMO_NINJALASER         { 0x0041, NewNinjaLaser }           // kojo/ninjalzr.c
#define DEMO_GUSEFFECT          { 0x0042, NewGasEffect }            // takabe/gas_efct.c
#define DEMO_SUBMARINEWATER     { 0x0043, NewSubEffect }            // takabe/sub_efct.c
#define DEMO_GHOST              { 0x0044, NewBlurPure }             // okajima/blurpure.c
#define DEMO_FAMASLIGHT         { 0x0045, NewFamasLight }           // kojo/famaslit.c
#define DEMO_HUMANSHADOW        { 0x0046, ? }                       // takabe/realshdw.c (PC-ONLY)
#define DEMO_BLOODHAZARD        { 0x0047, NewBloodHazard }          // kojo/bloodhzd.c
#define DEMO_BLOODDRIP          { 0x0048, NewBloodDrip }            // kojo/blooddrp.c
#define DEMO_NINJAGROUND        { 0x0049, NewWindCircle2 }          // takabe/windcrcl.c
#define DEMO_BOMBLIGHT          { 0x004a, NewBombLed }              // animal/liquid/bombled.c
#define DEMO_MGCROOMDISPLAY     { 0x004b, NewMGRoom }               // okajima/mg_room.c
#define DEMO_TEXT2              { 0x004c, NewTelop2 }               // takabe/telop.c

/*---------------------------------------------------------------------------*/
/*  NEWCHARA external declarations                                           */
/*---------------------------------------------------------------------------*/
#ifdef DECLARE_NEWCHARA_PROTOS

// XXX You CAN NOT let any code that knows the real signatures of these
// XXX functions see these prototypes!! They're declared 'extern NEWCHARA'
// XXX so we can compile CHARA tables without warnings about incompatible
// XXX pointer types.

extern NEWCHARA AN_Breath;                      /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_Smoke;                       /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_BlackSmoke;                  /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_BlackSmoke2;                 /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_MissileSmoke;                /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_RevolverFlash;               /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_RevolverSmoke;               /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_CaterpillerSmoke2;           /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_NinjaEye;                    /* --> anime/animconv/anime.c   */
extern NEWCHARA AN_Blast_high2;                 /* --> anime/animconv/anime.c   */
extern NEWCHARA NewDemoDoll;                    /* animal/doll/doll.c           */
extern NEWCHARA NewBombLed;                     /* animal/liquid/bombled.c      */
extern NEWCHARA NewMeryl3;                      /* animal/meryl3/meryl3.c       */
extern NEWCHARA NewMeryl72;                     /* animal/meryl72/meryl72.c     */
extern NEWCHARA NewNinjaBoss;                   /* animal/ninja/ninja.c         */
extern NEWCHARA NewSnake18;                     /* animal/snake18/snake18.c     */
extern NEWCHARA NewZako;                        /* animal/zako/zako.c           */
extern NEWCHARA NewZakoCommander;               /* animal/zako/zakocom.c        */
extern NEWCHARA NewZako10;                      /* animal/zako10/zako10.c       */
extern NEWCHARA NewZako10Commander;             /* animal/zako10/zk10com.c      */
extern NEWCHARA NewZako11A;                     /* animal/zako11a/zako11a.c     */
extern NEWCHARA NewZako11ACommander;            /* animal/zako11a/zk11acom.c    */
extern NEWCHARA NewZako11E;                     /* animal/zako11e/zako11e.c     */
extern NEWCHARA NewZako11ECommander;            /* animal/zako11e/zk11ecom.c    */
extern NEWCHARA NewZako11F;                     /* animal/zako11f/zako11f.c     */
extern NEWCHARA NewZako11FCommander;            /* animal/zako11f/zk11fcom.c    */
extern NEWCHARA NewZako14;                      /* animal/zako14/zako14.c       */
extern NEWCHARA NewZako14Commander;             /* animal/zako14/zk14com.c      */
extern NEWCHARA NewBlast;                       /* bullet/blast.c               */
extern NEWCHARA NewScenarioJirai;               /* bullet/jirai.c               */
extern NEWCHARA NewHind;                        /* chara/hind/hind.c            */
extern NEWCHARA NewHind2;                       /* chara/hind2/hind2.c          */
extern NEWCHARA NewPsychoMeryl;                 /* chara/meryl07b/meryl07b.c    */
extern NEWCHARA NewBelong;                      /* chara/others/belong.c        */
extern NEWCHARA NewFontText;                    /* chara/others/fonttext.c      */
extern NEWCHARA NewIntrudeCamera;               /* chara/others/intr_cam.c      */
extern NEWCHARA NewMotionSoundEffect;           /* chara/others/motse.c         */
extern NEWCHARA NewPocketEntry;                 /* chara/pocket/entry.c         */
extern NEWCHARA NewPocketBackground;            /* chara/pocket/pkt_back.c      */
extern NEWCHARA NewMemoryPsycho;                /* chara/psyco/mempsy.c         */
extern NEWCHARA NewPsychoMantis;                /* chara/psyco/psyco.c          */
extern NEWCHARA NewPsychoObject;                /* chara/psyco/psyobj.c         */
extern NEWCHARA NewDamageSmoke2;                /* chara/rope/dsmoke2.c         */
extern NEWCHARA NewLanding;                     /* chara/rope/landing.c         */
extern NEWCHARA NewPipe;                        /* chara/rope/pipe.c            */
extern NEWCHARA NewRope;                        /* chara/rope/rope.c            */
extern NEWCHARA NewSnakeBreath;                 /* chara/snake/breath.c         */
extern NEWCHARA NewSnake;                       /* chara/snake/sna_init.c       */
extern NEWCHARA NewTortureBed;                  /* chara/torture/bed.c          */
extern NEWCHARA NewAllItemBox;                  /* chara/torture/boxall.c       */
extern NEWCHARA NewJohnny;                      /* chara/torture/johnny.c       */
extern NEWCHARA NewPrisonNinja;                 /* chara/torture/ninja.c        */
extern NEWCHARA NewPrisonOtacon;                /* chara/torture/otacom.c       */
extern NEWCHARA NewTortureOcelot;               /* chara/torture/revolver.c     */
extern NEWCHARA NewPrisonSnake;                 /* chara/torture/sne_03c.c      */
extern NEWCHARA NewPrisonSnake2;                /* chara/torture/sne_03c.c      */
extern NEWCHARA NewTorture;                     /* chara/torture/torture.c      */
extern NEWCHARA NewWake;                        /* chara/wake/wake.c            */
extern NEWCHARA NewAsiatoKun;                   /* enemy/asiato.c               */
extern NEWCHARA NewAsiotoKun;                   /* enemy/asioto.c               */
extern NEWCHARA NewCameraSet;                   /* enemy/camera.c               */
extern NEWCHARA NewCamera2Set;                  /* enemy/camera.c               */
extern NEWCHARA NewCommander;                   /* enemy/command.c              */
extern NEWCHARA NewDemoAsiato;                  /* enemy/demoasi.c              */
extern NEWCHARA NewDemoKage;                    /* enemy/demokage.c             */
extern NEWCHARA NewDemoKatana;                  /* enemy/katana.c               */
extern NEWCHARA NewKikenKun;                    /* enemy/kiken.c                */
extern NEWCHARA NewMeryl7;                      /* enemy/meryl7.c               */
extern NEWCHARA NewMovingObject;                /* enemy/object.c               */
extern NEWCHARA NewSearchlight;                 /* enemy/searchli.c             */
extern NEWCHARA NewSmoke;                       /* enemy/smoke.c                */
extern NEWCHARA NewWallGcl;                     /* enemy/wall.c                 */
extern NEWCHARA NewSnakeWatcher;                /* enemy/watcher.c              */
extern NEWCHARA NewGoggleSight;                 /* equip/gglsight.c             */
extern NEWCHARA NewKogaku2;                     /* equip/kogaku2.c              */
extern NEWCHARA NewKogaku3;                     /* equip/kogaku2.c              */
extern NEWCHARA NewScope;                       /* equip/scope.c                */
extern NEWCHARA NewDemoCancel;                  /* game/cancel.c                */
extern NEWCHARA NewElevatorPanel;               /* game/evpanel.c               */
extern NEWCHARA NewItem;                        /* game/item.c                  */
extern NEWCHARA NewTextureLamp;                 /* game/lamp.c                  */
extern NEWCHARA NewMovieGCL;                    /* game/movie.c                 */
extern NEWCHARA NewPadControl;                  /* game/pad.c                   */
extern NEWCHARA NewPoint;                       /* game/point.c                 */
extern NEWCHARA NewSecond;                      /* game/second.c                */
extern NEWCHARA NewSecondAvailable;             /* game/second.c                */
extern NEWCHARA NewSelect;                      /* game/select.c                */
extern NEWCHARA NewSoundTest;                   /* game/sndtst.c                */
extern NEWCHARA NewToBeContinued;               /* game/tobcnt.c                */
extern NEWCHARA NewPadVibrationGcl;             /* game/vibrate.c               */
extern NEWCHARA NewVrWindow;                    /* koba/vr/vrwindow.c           */
extern NEWCHARA NewBloodDrip;                   /* kojo/blooddrp.c              */
extern NEWCHARA NewBloodHazard;                 /* kojo/bloodhzd.c              */
extern NEWCHARA NewFamasLight;                  /* kojo/famaslit.c              */
extern NEWCHARA NewHindBoss;                    /* kojo/hind.c                  */
extern NEWCHARA NewInverseLight;                /* kojo/inverlt.c               */
extern NEWCHARA NewInverseLight2;               /* kojo/inverlt2.c              */
extern NEWCHARA NewM1E1;                        /* kojo/m1e1.c                  */
extern NEWCHARA NewM1E1Camera;                  /* kojo/m1e1came.c              */
extern NEWCHARA NewM1E1Smoke;                   /* kojo/m1e1smke.c              */
extern NEWCHARA NewMGRex;                       /* kojo/mgrex.c                 */
extern NEWCHARA NewMGRexLaser;                  /* kojo/mgrexlzr.c              */
extern NEWCHARA NewNinjaLaser;                  /* kojo/ninjalzr.c              */
extern NEWCHARA NewSnowStorm;                   /* kojo/sstorm.c                */
extern NEWCHARA NewCountdownGcl;                /* menu/countdwn.c              */
extern NEWCHARA NewLoadData;                    /* menu/mload.c                 */
extern NEWCHARA NewSaveData;                    /* menu/mload.c                 */
extern NEWCHARA NewPocketCheck;                 /* menu/pocket.c                */
extern NEWCHARA NewPocketDownload;              /* menu/pocket.c                */
extern NEWCHARA NewPocketTask;                  /* menu/pocket.c                */
extern NEWCHARA NewPocketTaskSync;              /* menu/pocket.c                */
extern NEWCHARA NewStage10ADemo;                /* okajima/10a_demo.c           */
extern NEWCHARA NewStage11BDemo;                /* okajima/11b_demo.c           */
extern NEWCHARA NewStage11GDemo;                /* okajima/11g_demo.c           */
extern NEWCHARA NewBlinkTexture;                /* okajima/blink_tx.c           */
extern NEWCHARA NewBlood;                       /* okajima/blood.c              */
extern NEWCHARA NewBloodBl;                     /* okajima/blood_bl.c           */
extern NEWCHARA NewBloodCl;                     /* okajima/blood_cl.c           */
extern NEWCHARA NewBlastLine;                   /* okajima/blst_ln.c            */
extern NEWCHARA NewBlurSet;                     /* okajima/blur.c               */
extern NEWCHARA NewBlurPure;                    /* okajima/blurpure.c           */
extern NEWCHARA NewBubbleDSn;                   /* okajima/bub_d_sn.c           */
extern NEWCHARA NewBubbleP;                     /* okajima/bubble_p.c           */
extern NEWCHARA NewBubbleS;                     /* okajima/bubble_s.c           */
extern NEWCHARA NewBubbleT;                     /* okajima/bubble_t.c           */
extern NEWCHARA NewBulletEx;                    /* okajima/bullet.c             */
extern NEWCHARA NewCrane;                       /* okajima/crane.c              */
extern NEWCHARA NewCrashSmoke;                  /* okajima/crsh_smk.c           */
extern NEWCHARA NewKetchap_s;                   /* okajima/d_bloods.c           */
extern NEWCHARA NewDeathSpark;                  /* okajima/death_sp.c           */
extern NEWCHARA NewDog;                         /* okajima/dog/dog.c            */
extern NEWCHARA NewDuctMouse;                   /* okajima/ductmous.c           */
extern NEWCHARA NewFallSplash;                  /* okajima/fall_spl.c           */
extern NEWCHARA NewFloorSpark;                  /* okajima/flr_spa.c            */
extern NEWCHARA NewGunCamera;                   /* okajima/guncame.c            */
extern NEWCHARA NewHiyokoGcl;                   /* okajima/hiyoko.c             */
extern NEWCHARA NewItemDot;                     /* okajima/item_dot.c           */
extern NEWCHARA NewKeyItem;                     /* okajima/key_item.c           */
extern NEWCHARA NewBloodyMeryl;                 /* okajima/meryl10/mel10.c      */
extern NEWCHARA NewMGRoom;                      /* okajima/mg_room.c            */
extern NEWCHARA NewMouse;                       /* okajima/mouse.c              */
extern NEWCHARA NewPilotLamp;                   /* okajima/p_lamp.c             */
extern NEWCHARA NewPatrolLamp;                  /* okajima/pato_lmp.c           */
extern NEWCHARA NewPlasma;                      /* okajima/plasma.c             */
extern NEWCHARA NewPlasma2;                     /* okajima/plasma.c             */
extern NEWCHARA NewPlasmaGcl;                   /* okajima/plasma.c             */
extern NEWCHARA NewRedAlert;                    /* okajima/red_alrt.c           */
extern NEWCHARA NewEnvironmentLight;            /* okajima/red_alrt.c           */
extern NEWCHARA NewEnvironmentLight2;           /* okajima/red_alrt.c           */
extern NEWCHARA NewStage11Objects;              /* okajima/s11_objs.c           */
extern NEWCHARA NewScnHeadMark;                 /* okajima/scn_mark.c           */
extern NEWCHARA NewSmokeLine;                   /* okajima/smke_ln.c            */
extern NEWCHARA NewSmokeTarget;                 /* okajima/smktrgt.c            */
extern NEWCHARA NewSnowAreaSet;                 /* okajima/snowarea.c           */
extern NEWCHARA NewSpark;                       /* okajima/spark.c              */
extern NEWCHARA NewSplash;                      /* okajima/splash.c             */
extern NEWCHARA NewSubRoom;                     /* okajima/sub_room.c           */
extern NEWCHARA NewUji;                         /* okajima/uji.c                */
extern NEWCHARA NewCrow;                        /* okajima/valcan/crow.c        */
extern NEWCHARA NewDynamicContainer;            /* okajima/valcan/dyncon.c      */
extern NEWCHARA NewElevatorCrow;                /* okajima/valcan/ele_crow.c    */
extern NEWCHARA NewVulcan;                      /* okajima/valcan/valcan.c      */
extern NEWCHARA NewWallSpark;                   /* okajima/wall_spa.c           */
extern NEWCHARA NewWolf2;                       /* okajima/wolf/wolf2.c         */
extern NEWCHARA NewAbstractChange;              /* onoda/abst/ab_ch.c           */
extern NEWCHARA NewAbstractDemo1;               /* onoda/abst/ab_demo1.c        */
extern NEWCHARA NewAbstractDemo2;               /* onoda/abst/ab_demo2.c        */
extern NEWCHARA NewAbstract;                    /* onoda/abst/abst.c            */
extern NEWCHARA NewBriefingSelect;              /* onoda/brf/b_select.c         */
extern NEWCHARA NewJpeg;                        /* onoda/camera/camera.c        */
extern NEWCHARA NewCdChange;                    /* onoda/change/change.c        */
extern NEWCHARA NewSafetyCheck;                 /* onoda/change/safety.c (?)    */
extern NEWCHARA NewDemoSelect;                  /* onoda/demosel/demosel.c      */
extern NEWCHARA NewOpen;                        /* onoda/open/open.c            */
extern NEWCHARA NewOption;                      /* onoda/option/opt.c           */
extern NEWCHARA NewPreviousOperation;           /* onoda/preope/preope.c        */
extern NEWCHARA NewRanking;                     /* onoda/rank/rank.c            */
extern NEWCHARA NewArmsTechPresident;           /* onoda/s04b/at.c              */
extern NEWCHARA NewCape;                        /* onoda/s04b/cape.c            */
extern NEWCHARA NewOcelotBoss;                  /* onoda/s04b/revolver.c        */
extern NEWCHARA NewWire;                        /* onoda/s04b/wire.c            */
extern NEWCHARA NewBreakObject;                 /* takabe/breakobj.c            */
extern NEWCHARA NewButtonCheckerSet;            /* takabe/btn_chk.c             */
extern NEWCHARA NewCameraShake;                 /* takabe/camshake.c            */
extern NEWCHARA NewCutInCameraSet;              /* takabe/cat_in.c              */
extern NEWCHARA NewChair;                       /* takabe/chair.c               */
extern NEWCHARA NewCinemaScreenSet;             /* takabe/cinema.c              */
extern NEWCHARA NewDoor2;                       /* takabe/door2.c               */
extern NEWCHARA NewDrum2;                       /* takabe/drum2.c               */
extern NEWCHARA NewDummyFloor;                  /* takabe/dummy_fl.c            */
extern NEWCHARA NewDummyWall;                   /* takabe/dummy_wl.c            */
extern NEWCHARA NewDynamicFloorSet;             /* takabe/dymc_flr.c            */
extern NEWCHARA NewDynamicWallSet;              /* takabe/dymc_seg.c            */
extern NEWCHARA NewEndingTelop;                 /* takabe/ed_telop.c            */
extern NEWCHARA NewJimakuDisplay;               /* takabe/ed_telop.c            */
extern NEWCHARA NewElectricDamage;              /* takabe/elc_damg.c            */
extern NEWCHARA NewElectricFloor;               /* takabe/elc_flr.c             */
extern NEWCHARA NewElevator;                    /* takabe/elevator.c            */
extern NEWCHARA NewEndingRoll;                  /* takabe/ending2.c             */
extern NEWCHARA NewEnvironmentSoundSet;         /* takabe/env_snd.c             */
extern NEWCHARA NewEnvironmentMap;              /* takabe/envmap3.c             */
extern NEWCHARA NewFadeInOut;                   /* takabe/fadeio.c              */
extern NEWCHARA NewFadeInOutSet;                /* takabe/fadeio.c              */
extern NEWCHARA NewFindTrap;                    /* takabe/findtrap.c            */
extern NEWCHARA NewFocusView;                   /* takabe/focus.c               */
extern NEWCHARA NewFog;                         /* takabe/fog.c                 */
extern NEWCHARA NewFurnace;                     /* takabe/furnace.c             */
extern NEWCHARA NewGasEffectSet;                /* takabe/gas_efct.c            */
extern NEWCHARA NewGasEffect;                   /* takabe/gas_efct.c            */
extern NEWCHARA NewGasDamage;                   /* takabe/gasdamge.c            */
extern NEWCHARA NewGlassSet;                    /* takabe/glass.c               */
extern NEWCHARA NewGoggle;                      /* takabe/goggle.c              */
extern NEWCHARA NewGoggleIr;                    /* takabe/goggleir.c            */
extern NEWCHARA NewIrSensor;                    /* takabe/ir_cens.c             */
extern NEWCHARA NewJeepDrum;                    /* takabe/jeep/jdrum.c          */
extern NEWCHARA NewJeepEnemy;                   /* takabe/jeep_emy/jeep_emy.c   */
extern NEWCHARA NewJeepScroll;                  /* takabe/jeep_srl.c            */
extern NEWCHARA NewLifeUp;                      /* takabe/life_up.c             */
extern NEWCHARA NewLift;                        /* takabe/lift.c                */
extern NEWCHARA NewMGDemo1;                     /* takabe/mg_demo1.c            */
extern NEWCHARA NewMirror;                      /* takabe/mirror.c              */
extern NEWCHARA NewMonitor1;                    /* takabe/monitor1.c            */
extern NEWCHARA NewMosaicSet;                   /* takabe/mosaic.c              */
extern NEWCHARA NewFewDamageSet;                /* takabe/o2_damge.c            */
extern NEWCHARA NewPadDemo;                     /* takabe/pad_demo.c            */
extern NEWCHARA NewPanel;                       /* takabe/panel.c               */
extern NEWCHARA NewPanel2;                      /* takabe/panel2.c              */
extern NEWCHARA NewPaper;                       /* takabe/paper.c               */
extern NEWCHARA NewParkingJeep;                 /* takabe/pjeep.c               */
extern NEWCHARA NewParkingGate;                 /* takabe/pk_gate.c             */
extern NEWCHARA NewDrum;                        /* takabe/drum.c                */
extern NEWCHARA NewTimer;                       /* enemy/timer.c                */
extern NEWCHARA NewZako19;                      /* animal/zako19/zako19.c       */
extern NEWCHARA NewZako19Commander;             /* animal/zako19/zk19com.c      */
extern NEWCHARA NewPutObject;                   /* takabe/put_obj.c             */
extern NEWCHARA NewPutHazard;                   /* takabe/puthzd.c              */
extern NEWCHARA NewRasen2;                      /* takabe/rasen.c               */
extern NEWCHARA NewRasenElevator;               /* takabe/rasen_el.c            */
extern NEWCHARA NewRipples;                     /* takabe/ripples.c             */
extern NEWCHARA NewRippleSurface;               /* takabe/rsurface.c            */
extern NEWCHARA NewSepia;                       /* takabe/sepia.c               */
extern NEWCHARA NewMonotone;                    /* takabe/sepia.c               */
extern NEWCHARA NewShakeModelSet;               /* takabe/shakemdl.c            */
extern NEWCHARA NewShutter;                     /* takabe/shuter.c              */
extern NEWCHARA NewSpark2;                      /* takabe/spark2.c              */
extern NEWCHARA NewSubEffect;                   /* takabe/sub_efct.c            */
extern NEWCHARA NewTelop2;                      /* takabe/telop.c               */
extern NEWCHARA NewTelopSet;                    /* takabe/telop.c               */
extern NEWCHARA NewTelop;                       /* takabe/telop.c               */
extern NEWCHARA NewTexScroll;                   /* takabe/tex_scrl.c            */
extern NEWCHARA NewTruckTrap;                   /* takabe/tracktrp.c            */
extern NEWCHARA NewVibrationEditor;             /* takabe/vib_edit.c            */
extern NEWCHARA NewVoiceSystem;                 /* takabe/voicesys.c            */
extern NEWCHARA NewWindCircle;                  /* takabe/windcrcl.c            */
extern NEWCHARA NewWindCircle2;                 /* takabe/windcrcl.c            */
extern NEWCHARA NewWaterSurface;                /* takabe/wsurface.c            */
extern NEWCHARA NewWaterArea;                   /* takabe/wt_area.c             */
extern NEWCHARA NewWaterArea2;                  /* takabe/wt_area2.c            */
extern NEWCHARA NewWaterViewSet;                /* takabe/wt_view.c             */
extern NEWCHARA NewDoor;                        /* thing/door.c                 */
extern NEWCHARA NewEmitter;                     /* thing/emitter.c              */
extern NEWCHARA NewSnow;                        /* thing/snow.c                 */
extern NEWCHARA NewSphere;                      /* thing/sphere.c               */
extern NEWCHARA NewSphere2;                     /* thing/sphere2.c              */

#endif // DECLARE_NEWCHARA_PROTOS
#endif // __MGS_CHARALST_H__
