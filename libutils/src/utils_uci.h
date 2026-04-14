#ifndef _LIB_UTILS_UCI_H_
#define _LIB_UTILS_UCI_H_

#ifndef __free_required__
#define __free_required__
#endif

/**
 * @brief       获取指定 UCI 配置项的字符串值
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @return      仅当配置项为 string 类型时返回新申请的字符串，失败返回 NULL
 * @note        返回值需要调用者主动释放
 */
__free_required__ char *uci_config_get(const char *key);

/**
 * @brief       获取指定 UCI 列表配置项，并按分隔符拼接为字符串返回
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @param[in]   sep 列表拼接分隔符，传 NULL 时默认使用 ","
 * @return      仅当配置项为 list 类型时返回新申请的字符串，失败返回 NULL
 * @note        返回值需要调用者主动释放
 * @note        例如 option 值为 ["a", "b"]，sep 为 "|" 时，返回 "a|b"
 */
__free_required__ char *uci_config_get_list(const char *key, const char *sep);

/**
 * @brief       设置指定 UCI 配置项的值
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @param[in]   value 要写入的配置值
 * @return      0：成功 -1：失败
 */
int uci_config_set(const char *key, const char *value);

/**
 * @brief       向 UCI 列表类型配置项追加一个值
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @param[in]   value 要追加的列表项内容
 * @return      0：成功 -1：失败
 */
int uci_config_add_list(const char *key, const char *value);

/**
 * @brief       删除指定 UCI 配置项
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @return      0：成功 -1：失败
 */
int uci_config_del(const char *key);

/**
 * @brief       提交指定 UCI 配置包的修改
 * @param[in]   package_name UCI 配置包名称，如 network、system
 * @return      0：成功 -1：失败
 */
int uci_config_commit(const char *package_name);

/**
 * @brief       设置指定 UCI 配置项并立即提交
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @param[in]   value 要写入的配置值
 * @return      0：成功 -1：失败
 */
int uci_config_set_commit(const char *key, const char *value);

/**
 * @brief       向 UCI 列表类型配置项追加值并立即提交
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @param[in]   value 要追加的列表项内容
 * @return      0：成功 -1：失败
 */
int uci_config_add_list_commit(const char *key, const char *value);

/**
 * @brief       删除指定 UCI 配置项并立即提交
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @return      0：成功 -1：失败
 */
int uci_config_del_commit(const char *key);

#endif /* _LIB_UTILS_UCI_H_ */
