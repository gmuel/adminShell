/*
 * zfs_utils.h
 *
 *  Created on: 14.12.2026
 *      Author: lmadmin
 */

#ifndef INCLUDE_ZFS_UTILS_H_
#define INCLUDE_ZFS_UTILS_H_
#include <stdint.h>
#include <wchar.h>
#include <libspl/sys/time.h>
#include <sys/stdtypes.h>
#include <libzfs.h>
#include <libzutil.h>
#include <string>
/*
extern "C" {
libzfs_handle_t *libzfs_init(void);
void libzfs_fini(libzfs_handle_t *);
int zpool_log_history(libzfs_handle_t *,const char *);
int libzfs_errno(libzfs_handle_t *);
const char *libzfs_error_action(libzfs_handle_t *);
const char *libzfs_error_description(libzfs_handle_t *);
}
*/
namespace util {

class mnt_wrapper {
	mnttab* tab;
	void del();
public:

	mnt_wrapper();
	mnt_wrapper(const std::string&,const std::string&,const std::string&,const std::string&);
	~mnt_wrapper();
	const mnttab* operator->() const;
	mnttab* operator->();
};
boolean_t map_in(bool arg);
bool map_out(boolean_t arg);

class zpl_wrapper;
class zfh_wrapper;
/*
 * wrapper class for libzfs_handle_t
 */
class lzh_wrapper {
	libzfs_handle_t *lzh;

public:
	lzh_wrapper();
	~lzh_wrapper();
	/*
	 * _LIBZFS_H int zpool_log_history(libzfs_handle_t *, const char *);
	 */
	int log_history(const std::string& s) ;

	/*
	 * _LIBZFS_H int libzfs_errno(libzfs_handle_t *);
	 */
	int error_number();
	/*
	 * _LIBZFS_H const char *libzfs_error_action(libzfs_handle_t *);
	 */
	std::string error_action() const;
	/*
	 * _LIBZFS_H const char *libzfs_error_description(libzfs_handle_t *);
	 */
	std::string error_description() const;
	/*
	 * _LIBZFS_H int zfs_standard_error(libzfs_handle_t *, int, const char *);
	 */
	int std_error(int ec, const std::string& es);

	/*
	 * _LIBZFS_H void libzfs_mnttab_init(libzfs_handle_t *);
	 */
	void mnttab_init();
	/*
	 * _LIBZFS_H void libzfs_mnttab_fini(libzfs_handle_t *);
	 */
	void mnttab_fini();
	/*
	 * _LIBZFS_H void libzfs_mnttab_cache(libzfs_handle_t *, boolean_t);
	 */
	void mnttab_cache(bool t);
	/*
	 * _LIBZFS_H int libzfs_mnttab_find(libzfs_handle_t *, const char *,struct mnttab *);
	 */
	int mnttab_find(const std::string& s,mnt_wrapper& m);
	/*
	 * _LIBZFS_H void libzfs_mnttab_add(libzfs_handle_t *, const char *,const char *, const char *);
	 */
	void mnttab_add(const std::string& ,const std::string&, const std::string&);
	/*_LIBZFS_H void libzfs_mnttab_remove(libzfs_handle_t *, const char *);
	 *
	 */
	void mnttab_remove(const std::string&);

	//_LIBZFS_H zpool_handle_t *zpool_open(libzfs_handle_t *, const char *);

	zpl_wrapper zpl_open(const std::string&);

	//_LIBZFS_H zpool_handle_t *zpool_open_canfail(libzfs_handle_t *, const char *);
	zpl_wrapper zpl_open_canfail(const std::string&);
	//_LIBZFS_H void zpool_free_handles(libzfs_handle_t *);
	void zpl_free_handles();
	//_LIBZFS_H int zpool_iter(libzfs_handle_t *, zpool_iter_f, void *);
	int zpool_iter(zpool_iter_f, void *);
	/*
	 * _LIBZFS_H int zpool_create(libzfs_handle_t *, const char *, nvlist_t *,
    nvlist_t *, nvlist_t *);
	 */
	int zpool_create(const std::string&, nvlist_t *, nvlist_t *, nvlist_t *);

	/*
	 * _LIBZFS_H int zpool_label_disk(libzfs_handle_t *, zpool_handle_t *,
	 * 	const char *);
	 */
	int zpool_label_disk(zpool_handle_t *, const std::string&);
/*
 * _LIBZFS_H int zpool_prepare_and_label_disk(libzfs_handle_t *hdl,
    zpool_handle_t *, const char *, nvlist_t *vdev_nv, const char *prepare_str,
    char **lines[], int *lines_cnt);
 */
	int zpool_prepare_and_label_disk(zpool_handle_t *, const std::string&,
			nvlist_t *vdev_nv, const std::string& prepare_str, char **lines[],
			int *lines_cnt);
	/*_LIBZFS_H int zpool_import(libzfs_handle_t *, nvlist_t *, const char *,
	    char *altroot);*/
	int zpool_import(nvlist_t *, const std::string&, char *altroot);
	/*_LIBZFS_H int zpool_import_props(libzfs_handle_t *, nvlist_t *, const char *,
	    nvlist_t *, int);*/
	int zpool_import_props(nvlist_t *, const std::string&,
		    nvlist_t *, int);
	/*_LIBZFS_H char *zpool_vdev_name(libzfs_handle_t *, zpool_handle_t *, nvlist_t *,
	    int name_flags);*/
	char *zpool_vdev_name(zpool_handle_t *, nvlist_t *, int name_flags);

	/*_LIBZFS_H int zpool_events_next(libzfs_handle_t *, nvlist_t **, int *, unsigned,
	    int);*/
	/*_LIBZFS_H int zpool_events_clear(libzfs_handle_t *, int *);*/
	/*_LIBZFS_H int zpool_events_seek(libzfs_handle_t *, uint64_t, int);*/


	/*_LIBZFS_H int zfs_ioctl(libzfs_handle_t *, int, struct zfs_cmd *);*/
	/*_LIBZFS_H void zpool_explain_recover(libzfs_handle_t *, const char *, int,
	    nvlist_t *);*/

	//_LIBZFS_H zfs_handle_t *zfs_open(libzfs_handle_t *, const char *, int);
	zfh_wrapper zfs_open_wrp(const std::string&, int);
	/*
	 * _LIBZFS_H nvlist_t *zfs_valid_proplist(libzfs_handle_t *, zfs_type_t,
    nvlist_t *, uint64_t, zfs_handle_t *, zpool_handle_t *, boolean_t,
    const char *);
	 */
	/*LIBZFS_H int zfs_crypto_create(libzfs_handle_t *, char *, nvlist_t *,
	    nvlist_t *, boolean_t stdin_available, uint8_t **, uint_t *);*/

	/*_LIBZFS_H int zfs_crypto_clone_check(libzfs_handle_t *, zfs_handle_t *, char *,
	    nvlist_t *);*/

	/*_LIBZFS_H int zfs_crypto_attempt_load_keys(libzfs_handle_t *, const char *);*/
	int zfs_crypto_attempt_load_keys(const std::string&);

	/*
	 * _LIBZFS_H int zprop_get_list(libzfs_handle_t *, char *, zprop_list_t **,
    zfs_type_t);
	 */
	int zprop_get_list(char *, zprop_list_t **,
	    zfs_type_t);

	//_LIBZFS_H int zfs_iter_root(libzfs_handle_t *, zfs_iter_f, void *);
	int zfs_iter_root(zfs_iter_f, void *);

	/*_LIBZFS_H void zfs_foreach_mountpoint(libzfs_handle_t *, zfs_handle_t **,
	    size_t, zfs_iter_f, void *, boolean_t);*/
	void zfs_foreach_mountpoint(zfs_handle_t **, size_t,
			zfs_iter_f, void *, boolean_t);

	/*_LIBZFS_H int zfs_create(libzfs_handle_t *, const char *, zfs_type_t,
	    nvlist_t *);*/

	/*_LIBZFS_H int zfs_create_ancestors(libzfs_handle_t *, const char *);*/

	/*_LIBZFS_H int zfs_destroy_snaps_nvl(libzfs_handle_t *, nvlist_t *, boolean_t);*/
	/*_LIBZFS_H int zfs_destroy_snaps_nvl_os(libzfs_handle_t *, nvlist_t *);*/

	/*_LIBZFS_H int zfs_snapshot(libzfs_handle_t *, const char *, boolean_t,
	    nvlist_t *);*/
	int zfs_snapshot(const std::string&, boolean_t,
		    nvlist_t *);
	/*_LIBZFS_H int zfs_snapshot_nvl(libzfs_handle_t *hdl, nvlist_t *snaps,
	    nvlist_t *props);*/
	int zfs_snapshot(nvlist_t *snaps,
		    nvlist_t *props);

	/*
	 *_LIBZFS_H int zfs_send_resume(libzfs_handle_t *, sendflags_t *, int outfd,
    const char *);
	 */
	int zfs_send_resume(sendflags_t *, int outfd,
	    const std::string&);

	/*
	 * _LIBZFS_H nvlist_t *zfs_send_resume_token_to_nvlist(libzfs_handle_t *hdl,
    const char *token);*/

    /*
     * _LIBZFS_H int zfs_receive(libzfs_handle_t *, const char *, nvlist_t *,
    recvflags_t *, int, avl_tree_t *);
	 */
	int zfs_receive(const std::string&, nvlist_t *,
	    recvflags_t *, int, avl_tree_t *);

	/*_LIBZFS_H zfs_handle_t *zfs_path_to_zhandle(libzfs_handle_t *, const char *,
	    zfs_type_t);*/
	zfh_wrapper zfs_path_to_zfh(const std::string&,
		    zfs_type_t);
	/*_LIBZFS_H boolean_t zfs_dataset_exists(libzfs_handle_t *, const char *,
	    zfs_type_t);*/
	bool zfs_dataset_exsts(const std::string&,
		    zfs_type_t);

	//_LIBZFS_H boolean_t is_mounted(libzfs_handle_t *, const std::string&pecial, char **);
	bool ds_is_mounted(const std::string& special, char **);

	//_LIBZFS_H int zfs_nicestrtonum(libzfs_handle_t *, const std::string& uint64_t *);

	/*_LIBZFS_H int zpool_in_use(libzfs_handle_t *, int, pool_state_t *, char **,
	    boolean_t *);*/

	/*_LIBZFS_H int zfs_smb_acl_add(libzfs_handle_t *, char *, char *, char *);*/

	/*_LIBZFS_H int zfs_smb_acl_remove(libzfs_handle_t *, char *, char *, char *);*/

	/*_LIBZFS_H int zfs_smb_acl_purge(libzfs_handle_t *, char *, char *);*/

	/*_LIBZFS_H int zfs_smb_acl_rename(libzfs_handle_t *, char *, char *, char *,
	    char *);*/
};

class zpl_wrapper {
	zpool_handle_t *zph;
public:
	zpl_wrapper (zpool_handle_t *zpht);
	~zpl_wrapper();
	//_LIBZFS_H int zpool_export(zpool_handle_t *, boolean_t, const char *);
	//_LIBZFS_H int zpool_export_force(zpool_handle_t *, const char *);
};
class zfh_wrapper {
	zfs_handle_t *zht;
public:
	zfh_wrapper(zfs_handle_t *zhtt);
	~zfh_wrapper();
//	_LIBZFS_H int zfs_crypto_load_key(zfs_handle_t *, boolean_t, const std::string& );
	int zfh_crypto_load_key(bool, const std::string&);
//	_LIBZFS_H int zfs_crypto_unload_key(zfs_handle_t *);
	int zfh_crypto_unload_key();
	/*_LIBZFS_H int zfs_send(zfs_handle_t *, const std::string& , const std::string& ,
	    sendflags_t *, int, snapfilter_cb_t, void *, nvlist_t **);*/
	int zfh_send(const std::string& , const std::string& ,
		    sendflags_t *, int, snapfilter_cb_t, void *, nvlist_t **);
	/*_LIBZFS_H int zfs_send_one(zfs_handle_t *, const char *, int, sendflags_t *,
	    const char *);*/
	int zfh_send_one(const std::string& , int, sendflags_t *, const std::string& );
	/*_LIBZFS_H int zfs_send_progress(zfs_handle_t *, int, uint64_t *, uint64_t *);*/
	int zfh_send_progress(int, uint64_t *, uint64_t *);
	/*_LIBZFS_H int zfs_send_saved(zfs_handle_t *, sendflags_t *, int, const char *);*/
	int zfh_send_saved(sendflags_t *, int, const std::string& );
	/*_LIBZFS_H int zfs_promote(zfs_handle_t *);*/
	int zfh_promote();
	/*_LIBZFS_H int zfs_hold(zfs_handle_t *, const char *, const char *,
	    boolean_t, int);*/
	int zfh_hold(const std::string& , const std::string& ,
		    bool, int);
	/*_LIBZFS_H int zfs_hold_nvl(zfs_handle_t *, int, nvlist_t *);*/
	int zfh_hold_nvl(int, nvlist_t *);
	/*LIBZFS_H int zfs_release(zfs_handle_t *, const char *, const char *,
	 *  boolean_t);
	 */
	int zfh_release(const std::string& , const std::string& ,
		 bool);

	//_LIBZFS_H int zfs_get_holds(zfs_handle_t *, nvlist_t **);
};

}


#endif /* INCLUDE_ZFS_UTILS_H_ */
