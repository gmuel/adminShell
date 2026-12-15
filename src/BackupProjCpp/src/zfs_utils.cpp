/*
 * zfs_utils.cpp
 *
 *  Created on: 14.12.2026
 *      Author: lmadmin
 */




#include "include/zfs_utils.h"
namespace util {

mnt_wrapper::mnt_wrapper():tab(new mnttab){}
char *copyStr(const std::string& s){
	size_t lg = s.length();
	if(lg>0){
		char *tmp = new char[lg+1];
		for(size_t i = 0; i < lg; ++i){
			tmp[i] = s[i];
		}
		tmp[lg] = '\0';
		return tmp;
	}
	return new char[]{'\0'};
}
mnt_wrapper::mnt_wrapper(const std::string& sd, const std::string& mp, const std::string& fs, const std::string& op):
		tab(new mnttab){
	tab->mnt_special = copyStr(sd);
	tab->mnt_mountp  = copyStr(mp);
	tab->mnt_fstype  = copyStr(fs);
	tab->mnt_mntopts = copyStr(op);
}
mnt_wrapper::~mnt_wrapper(){
	del();
}
void mnt_wrapper::del(){
	delete[] tab->mnt_special;
	delete[] tab->mnt_mountp;
	delete[] tab->mnt_fstype;
	delete[] tab->mnt_mntopts;
	delete tab;
	tab = 0;
}
const mnttab *mnt_wrapper::operator->() const {
	return tab;
}
mnttab *mnt_wrapper::operator ->(){
	return tab;
}
boolean_t map_in(bool arg){
	return arg == true?boolean_t::B_TRUE:boolean_t::B_FALSE;
}
bool map_out(boolean_t arg){
	return arg == boolean_t::B_TRUE;
}


lzh_wrapper::lzh_wrapper():lzh(libzfs_init()){}

lzh_wrapper::~lzh_wrapper(){libzfs_fini(lzh);}

int lzh_wrapper::log_history(const std::string& s){
	return zpool_log_history(lzh,s.c_str());
}
int lzh_wrapper::error_number(){
	return libzfs_errno(lzh);
}
std::string lzh_wrapper::error_action()const{
	return std::string(libzfs_error_action(lzh));
}

std::string lzh_wrapper::error_description() const {
	return std::string(libzfs_error_description(lzh));
}
int lzh_wrapper::std_error(int ec, const std::string& es){
	return zfs_standard_error(lzh, ec, es.c_str());
}

void lzh_wrapper::mnttab_init(){
	libzfs_mnttab_init(lzh);
}

void lzh_wrapper::mnttab_fini(){
	libzfs_mnttab_fini(lzh);
}

void lzh_wrapper::mnttab_cache(bool t){
	libzfs_mnttab_cache(lzh, map_in(t));
}

int lzh_wrapper::mnttab_find(const std::string& s,mnt_wrapper& m){
	return libzfs_mnttab_find(lzh, s.c_str(),m.operator ->());
}

void lzh_wrapper::mnttab_add(const std::string& sd,const std::string& mp, const std::string& op){
	libzfs_mnttab_add(lzh, sd.c_str(),mp.c_str(), op.c_str());
}
/*_LIBZFS_H void libzfs_mnttab_remove(libzfs_handle_t *, const char *);
 *
 */
void lzh_wrapper::mnttab_remove(const std::string& sd){
	libzfs_mnttab_remove(lzh, sd.c_str());
}

//_LIBZFS_H zpool_handle_t *zpool_open(libzfs_handle_t *, const char *);

zpl_wrapper lzh_wrapper::zpl_open(const std::string& pn){
	return zpl_wrapper(zpool_open(this->lzh, pn.c_str()));
}
//zpool_handle_t *zpool_open_canfail(libzfs_handle_t *, const char *);
zpl_wrapper lzh_wrapper::zpl_open_canfail(const std::string& pn){
	return zpl_wrapper(zpool_open_canfail(lzh, pn.c_str()));
}
	//_LIBZFS_H void zpool_free_handles(libzfs_handle_t *);
void lzh_wrapper::zpl_free_handles(){
	zpool_free_handles(lzh);
}

//_LIBZFS_H zfs_handle_t *zfs_open(libzfs_handle_t *, const char *, int);
zfh_wrapper lzh_wrapper::zfs_open_wrp(const std::string& op, int flg){
	return zfh_wrapper(zfs_open(lzh, op.c_str(), flg));
}

zpl_wrapper::zpl_wrapper(zpool_handle_t *zpht):zph(zpht){}
zpl_wrapper::~zpl_wrapper(){zpool_close(zph);}

zfh_wrapper::zfh_wrapper(zfs_handle_t *hdl):zht(hdl){}
zfh_wrapper::~zfh_wrapper(){zfs_close(zht);}

zfh_wrapper lzh_wrapper::zfs_path_to_zfh(const std::string &dsn,
		zfs_type_t zt) {
	return zfh_wrapper(zfs_path_to_zhandle(lzh,dsn.c_str(),zt));
}

bool lzh_wrapper::zfs_dataset_exsts(const std::string &dsn, zfs_type_t zt) {
	return map_out(zfs_dataset_exists(lzh,dsn.c_str(),zt));
}

bool lzh_wrapper::ds_is_mounted(const std::string &special, char **f) {
	return map_out(is_mounted(lzh,special.c_str(), f));

}

int zfh_wrapper::zfh_crypto_load_key(bool bool1, const std::string &allocator) {
	return zfs_crypto_load_key(zht,map_in(bool1),allocator.c_str());
}

int zfh_wrapper::zfh_crypto_unload_key() {
	return zfs_crypto_unload_key(zht);
}

int zfh_wrapper::zfh_send(const std::string &allocator,
		const std::string &allocator1, sendflags_t *sf, int sflg,
		snapfilter_cb_t fct, void* vp, nvlist_t **nvl) {
	return zfs_send(zht,allocator.c_str(),allocator1.c_str(),sf,sflg,fct,vp,nvl);
}

int zfh_wrapper::zfh_send_one(const std::string &allocator, int int1,
		sendflags_t *sf, const std::string &allocator1) {
	return zfs_send_one(zht,allocator.c_str(),int1,sf,allocator1.c_str());
}

int zfh_wrapper::zfh_send_progress(int int1, uint64_t *u1, uint64_t *u2) {
	return zfs_send_progress(zht,int1,u1,u2);
}

int zfh_wrapper::zfh_send_saved(sendflags_t *sf, int int1,
		const std::string &allocator) {
	return zfs_send_saved(zht,sf,int1,allocator.c_str());
}

int zfh_wrapper::zfh_promote() {
	return zfs_promote(zht);
}

int zfh_wrapper::zfh_hold(const std::string &allocator,
		const std::string &allocator1, bool bool1, int int1) {
	return zfs_hold(zht,allocator.c_str(),allocator1.c_str(),map_in(bool1),int1);
}

int zfh_wrapper::zfh_hold_nvl(int int1, nvlist_t *nvl) {
	return zfs_hold_nvl(zht,int1,nvl);
}

int zfh_wrapper::zfh_release(const std::string &allocator,
		const std::string &allocator1, bool en) {
	return zfs_release(zht,allocator.c_str(),allocator1.c_str(),map_in(en));
}

}
int main(){}
