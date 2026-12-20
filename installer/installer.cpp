#include <cstdio>
#include <cstring>
#include <cerrno>
#include <string>
#include <vector>
#include "sha256.h"
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#ifndef RGL_HOST_TEST
#include <sys/file.h>
#include <sys/process.h>
#include <lv2/systime.h>
extern "C" {
#include "ui.h"
}
SYS_PROCESS_PARAM(1001, 0x100000);
#include <sysutil/msg.h>
#include <sysutil/sysutil.h>
#endif
using std::string;
static string root="/dev_hdd0";
static string dir(){return root+"/tmp/wm_res/RGL_Overlay_Staging";}
static string aut(){return root+"/autoexec.bat";}
static string combo(){return root+"/tmp/wm_combo/wm_custom_l3_r3";}
#ifdef RGL_HOST_TEST
static bool exists(const string& p){struct stat st{};return stat(p.c_str(),&st)==0;}
static void trace(const char*,int=0){}
#else
static void trace(const char* label,int rc=0){
 s32 fd;u64 n;char b[512];
 int l=snprintf(b,sizeof b,"%s rc=%08x\n",label,(unsigned)rc);
 if(l>0&&sysLv2FsOpen("/dev_hdd0/game/RGLPO0001/USRDIR/setup108.log",SYS_O_WRONLY|SYS_O_CREAT|SYS_O_APPEND,&fd,0644,nullptr,0)==0){
  sysLv2FsWrite(fd,b,(size_t)(l<(int)sizeof b?l:(int)sizeof b-1),&n);sysLv2FsClose(fd);
 }
}
static bool exists(const string& p){sysFSStat st{};int rc=sysLv2FsStat(p.c_str(),&st);trace(p.c_str(),rc);return rc==0;}
#endif
#ifdef RGL_HOST_TEST
static bool read_file(const string& p,string& out,size_t cap=65536){
 FILE* f=fopen(p.c_str(),"rb"); if(!f)return false;char b[4096];out.clear();
 for(;;){size_t n=fread(b,1,sizeof b,f);if(out.size()+n>cap){fclose(f);return false;}out.append(b,n);if(n<sizeof b)break;}
 bool ok=!ferror(f);fclose(f);return ok;
}
static bool exclusive(const string& p,const string& data){
 int fd=open(p.c_str(),O_WRONLY|O_CREAT|O_EXCL,0644);if(fd<0)return false;
 size_t n=0;bool ok=true;while(n<data.size()){ssize_t w=write(fd,data.data()+n,data.size()-n);if(w<=0){ok=false;break;}n+=(size_t)w;}
 if(close(fd)!=0)ok=false;
 if(!ok){unlink(p.c_str());return false;}string check;return read_file(p,check,131072)&&check==data;
}
static bool replace(const string& p,const string& data){
 const string t=p+".rgl-new";if(!exclusive(t,data))return false;
 if(rename(t.c_str(),p.c_str())!=0){unlink(t.c_str());return false;}
 string check;return read_file(p,check,131072)&&check==data;
}
#else
static bool read_file(const string& p,string& out,size_t cap=65536){
 s32 fd;int rc=sysLv2FsOpen(p.c_str(),SYS_O_RDONLY,&fd,0,nullptr,0);trace(p.c_str(),rc);
 if(rc)return false;
 out.clear();char b[4096];
 for(;;){u64 n=0;rc=sysLv2FsRead(fd,b,sizeof b,&n);if(rc||n>sizeof b||out.size()+n>cap){sysLv2FsClose(fd);trace("READ_FAIL",rc);return false;}out.append(b,(size_t)n);if(n==0)break;}
 return sysLv2FsClose(fd)==0;
}
static bool exclusive(const string& p,const string& data){
 s32 fd;int rc=sysLv2FsOpen(p.c_str(),SYS_O_WRONLY|SYS_O_CREAT|SYS_O_EXCL,&fd,0644,nullptr,0);trace(p.c_str(),rc);if(rc)return false;
 u64 written=0;rc=sysLv2FsWrite(fd,data.data(),data.size(),&written);
 int sync=sysLv2FsFsync(fd);int c=sysLv2FsClose(fd);if(!rc)rc=sync;trace("WRITE",rc?rc:c);
 if(rc||c||written!=data.size()){sysLv2FsUnlink(p.c_str());return false;}
 string check;return read_file(p,check,131072)&&check==data;
}
static bool replace(const string& p,const string& data){
 const string t=p+".rgl-new", backup=p+".rgl-swap";
 if(exists(t)||exists(backup)){trace("STALE_TRANSACTION");return false;}
 if(!exclusive(t,data))return false;
 bool had=exists(p);string original;
 if(had){
  if(!read_file(p,original,131072)){sysLv2FsUnlink(t.c_str());return false;}
  int rc=sysLv2FsRename(p.c_str(),backup.c_str());trace("MOVE_ORIGINAL",rc);
  if(rc){sysLv2FsUnlink(t.c_str());return false;}
 }
 int rc=sysLv2FsRename(t.c_str(),p.c_str());trace("MOVE_NEW",rc);
 if(rc){
  if(had){int restore=sysLv2FsRename(backup.c_str(),p.c_str());trace("ROLLBACK",restore);}
  sysLv2FsUnlink(t.c_str());return false;
 }
 string check;
 if(!read_file(p,check,131072)||check!=data){
  trace("VERIFY_FAILED");
  if(had&&read_file(backup,check,131072)&&check==original){
   // Preserve failed new data and original if either rename fails.
   if(sysLv2FsRename(p.c_str(),t.c_str())==0)trace("ROLLBACK",sysLv2FsRename(backup.c_str(),p.c_str()));
  }
  return false;
 }
 if(had){int clean=sysLv2FsUnlink(backup.c_str());trace("REMOVE_SWAP",clean);}
 return true;
}
#endif
static bool exact(const string& p,const string& expected){string b;return read_file(p,b,131072)&&b==expected;}
static int create_dir(const string& p){
#ifdef RGL_HOST_TEST
 return mkdir(p.c_str(),0755);
#else
 int rc=sysLv2FsMkdir(p.c_str(),0755);trace(p.c_str(),rc);return rc;
#endif
}
static bool make_dir(const string& p){return exists(p)||create_dir(p)==0;}
static const char* basename108="RGL-Overlay-1.0.8-Game-Time.sprx";
static const char* startup="/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/start-overlay-10s.bat";
static const string loader="/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/RGL-Overlay-1.0.8-Game-Time.sprx";
static const string start_script="# RGL OVERLAY 095PRO RECOVERY BEGIN\r\nwait xmb\r\nabort if not xmb\r\nabort if L1\r\nabort if not exist "+loader+"\r\n/loadprx_ps3?slot=0&prx="+loader+"\r\n# RGL OVERLAY 095PRO RECOVERY END\r\n";
static const string call_line=string("call ")+startup;
static const string shortcut="logfile /dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/combo.trace\nlog L3_R3\nlogfile /dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/benchmark.toggle\nlog RGL\nbeep1\n";
static bool overlay_ref(const string& l){return l.find("RGLOverlay")!=string::npos||l.find("RGL_Overlay_Staging")!=string::npos||l.find("VshFpsCounter")!=string::npos||l.find("RGL-Overlay-")!=string::npos;}
static bool known_load(const string& l){return l=="/loadprx_ps3?slot=0&prx=/dev_hdd0/plugins/RGLOverlay/RGLOverlay.sprx"||l=="/loadprx_ps3?slot=0&prx=/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/VshFpsCounter-0.9.5-ProV4-80.sprx";}
static bool rewrite_auto(const string& old,string& out,bool add){out.clear();size_t pos=0;bool found=false;while(pos<old.size()){size_t e=old.find('\n',pos);if(e==string::npos)e=old.size();string raw=old.substr(pos,e-pos),line=raw;if(!line.empty()&&line.back()=='\r')line.pop_back();bool recognized=line==call_line||known_load(line);if(recognized){if(add&&!found){out+=call_line+(raw.size()>line.size()?"\r\n":"\n");found=true;}}else{if(overlay_ref(line)&&!line.empty()&&line[0]!='#')return false;out+=old.substr(pos,e-pos+(e<old.size()?1:0));}pos=e+1;}if(add&&!found){if(!out.empty()&&out.back()!='\n')out+='\n';out+="\n# RGL Overlay 1.0.8\nwait xmb\n"+call_line+"\n";}return true;}
static bool supported_start(const string& s){if(s==start_script)return true;size_t pos=0;unsigned loads=0;while(pos<s.size()){size_t e=s.find('\n',pos);if(e==string::npos)e=s.size();string l=s.substr(pos,e-pos);if(!l.empty()&&l.back()=='\r')l.pop_back();if(l.find("/loadprx_ps3?slot=0&prx=/dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/")==0){if(++loads>1||l.find(".sprx")==string::npos)return false;}else if(!l.empty()&&l[0]!='#'&&l!="wait xmb"&&l!="wait 10"&&l!="abort if not xmb"&&l!="abort if L1"&&l.find("abort if not exist /dev_hdd0/tmp/wm_res/RGL_Overlay_Staging/")!=0)return false;pos=e+1;}return loads==1;}
struct Change{string path,before,after;bool had;};
static bool prepare(std::vector<Change>& changes,const string& path,const string& after){bool had=exists(path);string before;if(had&&!read_file(path,before,131072))return false;if(!had||before!=after)changes.push_back({path,before,after,had});return true;}
static bool erase_file(const string& p){
#ifdef RGL_HOST_TEST
 return unlink(p.c_str())==0;
#else
 return sysLv2FsUnlink(p.c_str())==0;
#endif
}
static bool sha_ok(const string& b){Sha256 h;h.update(b.data(),b.size());char out[65];h.hex(out);return b.size()==28656&&!strcmp(out,"adf3a083435982a095e1d5f6ff6299c36ad7e34a63f27b81648d6de4a482697a");}
static const char* install(const string& payload){
 string b,old,boot; if(!exists(root+"/plugins/webftp_server.sprx")||!exists(root+"/tmp/wm_res/VshFpsCounter.sprx"))return "STOP: webMAN MOD Full required.";
 if(!read_file(payload,b,131072)||!sha_ok(b))return "STOP: bundled SPRX hash mismatch.";
 for(auto f:{"/boot_plugins.txt","/boot_plugins_nocobra.txt","/boot_init.txt","/onxmb.bat"}){string p=root+f;if(exists(p)&&(!read_file(p,boot,65536)||overlay_ref(boot)))return "STOP: conflicting overlay in boot configuration.";}
 if(!make_dir(dir())||!make_dir(root+"/tmp/wm_combo"))return "STOP: cannot create directories.";
 string p=dir()+"/"+basename108;if(exists(p)&&!exact(p,b))return "STOP: existing final SPRX differs; preserved.";
 std::vector<Change> changes;if(!prepare(changes,p,b))return "STOP: payload unreadable.";
 string sp=dir()+"/start-overlay-10s.bat";if(exists(sp)&&(!read_file(sp,old)||!supported_start(old)))return "STOP: unknown overlay startup script; preserved.";
 if(!prepare(changes,sp,start_script))return "STOP: startup unreadable.";
 string cal=dir()+"/fps_calibration_ppm.txt";if(!exists(cal)&&!prepare(changes,cal,"1000000\n"))return "STOP: calibration failed.";
 // Respect an unrelated custom shortcut. It is optional for visibility, not FPS reset.
 string c;bool combo_conflict=false;if(exists(combo())){if(!read_file(combo(),c))return "STOP: shortcut unreadable.";if(c.find("RGLOverlay/benchmark.toggle")!=string::npos||c.find("RGL_Overlay_Staging/benchmark.toggle")!=string::npos){if(!prepare(changes,combo(),shortcut))return "STOP: shortcut unreadable.";}else combo_conflict=true;}else if(!prepare(changes,combo(),shortcut))return "STOP: shortcut failed.";
 string a1=aut(),a2=root+"/tmp/wm_res/autoexec.bat",o1,o2,n1,n2;bool h1=exists(a1),h2=exists(a2);if((h1&&!read_file(a1,o1))||(h2&&!read_file(a2,o2)))return "STOP: autoexec unreadable.";
 if(h1&&h2&&o1!=o2)return "STOP: two different autoexec scripts; preserved.";
 if(!rewrite_auto(h1?o1:o2,n1,true))return "STOP: unknown overlay autostart; preserved.";
 if(!prepare(changes,a1,n1)||(h2&&!prepare(changes,a2,n1)))return "STOP: cannot prepare autoexec.";
 if(changes.empty())return "Already installed: restart only if needed.";
 // Persist original files and desired files before making any change. Never delete existing backups.
 string tx=dir()+"/installer108-transaction";for(unsigned i=0;exists(tx)&&i<1000;i++)tx=dir()+"/installer108-transaction-"+std::to_string(i+1);if(exists(tx)||!make_dir(tx))return "STOP: cannot create backup directory.";
 for(size_t i=0;i<changes.size();i++){auto& x=changes[i];string q=tx+"/"+std::to_string(i);if(!exclusive(q+".path",x.path+"\n"+(x.had?"present\n":"absent\n"))||!exclusive(q+".before",x.before)||!exclusive(q+".after",x.after))return "STOP: backup failed; startup unchanged.";}
 size_t done=0;for(;done<changes.size();done++){auto& x=changes[done];if((x.had&&!exact(x.path,x.before))||(!x.had&&exists(x.path)))break;if(!(x.had?replace(x.path,x.after):exclusive(x.path,x.after)))break;}
 if(done!=changes.size()){bool restored=true;for(size_t i=done+1;i>0;i--){auto& x=changes[i-1];if(exact(x.path,x.after)){if(!(x.had?replace(x.path,x.before):erase_file(x.path)))restored=false;}else if(x.had?!exact(x.path,x.before):exists(x.path))restored=false;}return restored?"STOP: update failed; original files restored.":"STOP: update failed; inspect transaction backup before reboot.";}
 if(!exclusive(tx+"/COMPLETE.txt","Installed 1.0.8; restart required.\n"))return "STOP: journal incomplete; inspect before restart.";
 return combo_conflict?"Installed. Restart PS3. Existing L3+R3 shortcut preserved.":"Installed 1.0.8. Exit and restart PS3.";
}
#ifdef RGL_HOST_TEST
int main(int argc,char** argv){if(argc!=3)return 2;root=argv[1];puts(install(argv[2]));}
#else
extern "C" {
#include "gfx.h"
}
static unsigned pad_bits[7]={};
extern "C" void read_pad(void){sysUtilCheckCallback();unsigned old=held;held=pressed=0;padInfo2 info={};int rc=ioPadGetInfo2(&info);if((unsigned)rc==PAD_ERROR_NOT_INITIALIZED){ioPadInit(7);return;}if(rc||info.info&1){memset(pad_bits,0,sizeof pad_bits);return;}for(unsigned i=0;i<7;i++){if(!(info.port_status[i]&1)){pad_bits[i]=0;continue;}padData d={};if(!ioPadGetData(i,&d)&&d.len>=4)pad_bits[i]=((unsigned(d.button[2])&255)<<8)|(unsigned(d.button[3])&255);held|=pad_bits[i];}pressed=held&~old;}
int main(){const char* path="/dev_hdd0/game/RGLPO0001/USRDIR";const ui_app app={"RGL Overlay","1.0.8 Final",path};ui_init(&app);ioPadInit(7);gfx_tex logo={};bool logo_ok=false;string image;if(read_file(string(path)+"/logo.argb",image)&&image.size()==65536){void* d=gfx_tex_new(&logo,128,128,GFX_TEX_A8R8G8B8,1);if(d){for(int y=0;y<128;y++)memcpy((unsigned char*)d+y*logo.pitch,image.data()+y*512,512);logo_ok=true;}}
 bool ready=false,done=false;const char* result="";while(!quit){read_pad();if(!held)ready=true;if(ready&&(pressed&(BTN_CIRCLE|BTN_START)))break;if(ready&&!done&&(pressed&BTN_CROSS)){result=install(string(path)+"/"+basename108);trace(result);done=true;ready=false;}begin_frame();background();title();if(logo_ok)tex_rect(&logo,SW-MG-128,TOP+10,128,128,WHITE);text_fit(MG,TOP+25,F_TITLE,0x21d9ffff,SW-2*MG-160,"RGL OVERLAY 1.0.8 FINAL");rect(MG,TOP+85,SW-2*MG-160,3,0xe72ba7ff);card(MG,TOP+165,SW-2*MG,SH-TOP-330);text_wrap(MG+25,TOP+205,F_MED,done?(strncmp(result,"STOP",4)?GREEN:YELLOW):WHITE,SW-2*MG-50,5,done?result:"Install or upgrade RGL Overlay. Compatible CFW, Cobra and webMAN MOD Full required. Existing startup files are backed up. No live unload, no clock changes.");text_wrap(MG+25,TOP+390,F_BODY,GREY,SW-2*MG-50,3,"After successful installation restart PS3. Reset FPS: PS menu open about 4 seconds, then return to game. GAME TIME continues.");footer(done?"CIRCLE exit":"CROSS install / update  CIRCLE cancel");ui_flip();}ui_end();return 0;}
#endif
