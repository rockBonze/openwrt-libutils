#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <uci.h>

#include "utils.h"
#include "utils_uci.h"

/**
 * @brief       根据配置路径初始化 UCI 指针对象
 * @param[in]   ctx UCI 上下文
 * @param[out]  ptr 解析后的 UCI 指针
 * @param[in]   key UCI 配置路径
 * @param[in]   value 可选的目标值，供 set/add_list 使用
 * @return      0：成功 -1：失败
 */
static int uci_config_prepare_ptr(struct uci_context *ctx, struct uci_ptr *ptr,
                                  const char *key, const char *value,
                                  char **lookup_key)
{
    if (!ctx || !ptr || !key || !*key || !lookup_key) {
        return -1;
    }

    memset(ptr, 0, sizeof(*ptr));
    *lookup_key = NULL;

    *lookup_key = utils_strdup((char *)key);
    if (!*lookup_key) {
        return -1;
    }

    if (uci_lookup_ptr(ctx, ptr, *lookup_key, true) != UCI_OK) {
        utils_free((void **)lookup_key);
        return -1;
    }

    ptr->value = value;
    return 0;
}

/**
 * @brief       提交当前 UCI 指针所属配置包
 * @param[in]   ctx UCI 上下文
 * @param[in]   ptr 已解析完成的 UCI 指针
 * @return      0：成功 -1：失败
 */
static int uci_config_commit_ptr(struct uci_context *ctx, struct uci_ptr *ptr)
{
    if (!ctx || !ptr || !ptr->p) {
        return -1;
    }

    return (uci_commit(ctx, &ptr->p, false) == UCI_OK) ? 0 : -1;
}

/**
 * @brief       查找并返回指定 key 对应的 UCI option
 * @param[in]   ctx UCI 上下文
 * @param[out]  ptr 供查找过程使用的 UCI 指针对象
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @return      成功返回 option 指针，失败返回 NULL
 * @note        返回的 option 依赖于 ctx 生命周期，调用者不得跨 ctx 使用
 */
static struct uci_option *uci_config_lookup_option(struct uci_context *ctx,
                                                   struct uci_ptr *ptr,
                                                   const char *key,
                                                   char **lookup_key)
{
    if (uci_config_prepare_ptr(ctx, ptr, key, NULL, lookup_key) != 0) {
        return NULL;
    }

    if (!(ptr->flags & UCI_LOOKUP_COMPLETE) || !ptr->o) {
        return NULL;
    }

    return ptr->o;
}

/**
 * @brief       获取指定 UCI 配置项的字符串值
 * @param[in]   key UCI 配置路径
 * @return      成功返回新申请的字符串，失败返回 NULL
 * @note        返回值需要调用者主动释放
 */
char *uci_config_get(const char *key)
{
    struct uci_context *ctx;
    struct uci_ptr ptr;
    struct uci_option *option;
    char *lookup_key = NULL;
    char *value = NULL;

    if (!key || !*key) {
        return NULL;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return NULL;
    }

    option = uci_config_lookup_option(ctx, &ptr, key, &lookup_key);
    if (!option || option->type != UCI_TYPE_STRING) {
        goto done;
    }

    value = utils_strdup(option->v.string);

done:
    utils_free((void **)&lookup_key);
    uci_free_context(ctx);
    return value;
}

/**
 * @brief       获取指定 UCI 列表配置项，并按分隔符拼接为字符串返回
 * @param[in]   key UCI 配置路径，格式通常为 package.section.option
 * @param[in]   sep 列表拼接分隔符，传 NULL 时默认使用 ","
 * @return      仅当配置项为 list 类型时返回新申请的字符串，失败返回 NULL
 * @note        返回值需要调用者主动释放
 * @note        例如 option 值为 ["a", "b"]，sep 为 "|" 时，返回 "a|b"
 */
char *uci_config_get_list(const char *key, const char *sep)
{
    struct uci_context *ctx;
    struct uci_ptr ptr;
    struct uci_option *option;
    struct uci_element *element;
    char *lookup_key = NULL;
    char *value = NULL;
    const char *delim = sep ? sep : ",";
    size_t delim_len = strlen(delim);
    size_t total_len = 0;
    size_t item_count = 0;

    if (!key || !*key) {
        return NULL;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return NULL;
    }

    option = uci_config_lookup_option(ctx, &ptr, key, &lookup_key);
    if (!option || option->type != UCI_TYPE_LIST) {
        goto done;
    }

    uci_foreach_element(&option->v.list, element) {
        total_len += strlen(element->name);
        if (item_count > 0) {
            total_len += delim_len;
        }
        item_count++;
    }

    if (total_len == 0) {
        value = utils_strdup("");
        goto done;
    }

    value = calloc(1, total_len + 1);
    if (!value) {
        goto done;
    }

    uci_foreach_element(&option->v.list, element) {
        if (*value) {
            strcat(value, delim);
        }
        strcat(value, element->name);
    }

done:
    utils_free((void **)&lookup_key);
    uci_free_context(ctx);
    return value;
}

/**
 * @brief       设置指定 UCI 配置项的值
 * @param[in]   key UCI 配置路径
 * @param[in]   value 要写入的配置值
 * @return      0：成功 -1：失败
 */
int uci_config_set(const char *key, const char *value)
{
    struct uci_context *ctx;
    struct uci_ptr ptr;
    char *lookup_key = NULL;
    int ret = -1;

    if (!key || !*key || !value) {
        return -1;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return -1;
    }

    if (uci_config_prepare_ptr(ctx, &ptr, key, value, &lookup_key) != 0) {
        goto done;
    }

    if (uci_set(ctx, &ptr) != UCI_OK) {
        goto done;
    }

    if (!ptr.p || uci_save(ctx, ptr.p) != UCI_OK) {
        goto done;
    }

    ret = 0;

done:
    utils_free((void **)&lookup_key);
    uci_free_context(ctx);
    return ret;
}

/**
 * @brief       向 UCI 列表类型配置项追加一个值
 * @param[in]   key UCI 配置路径
 * @param[in]   value 要追加的列表项内容
 * @return      0：成功 -1：失败
 */
int uci_config_add_list(const char *key, const char *value)
{
    struct uci_context *ctx;
    struct uci_ptr ptr;
    char *lookup_key = NULL;
    int ret = -1;

    if (!key || !*key || !value) {
        return -1;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return -1;
    }

    if (uci_config_prepare_ptr(ctx, &ptr, key, value, &lookup_key) != 0) {
        goto done;
    }

    if (uci_add_list(ctx, &ptr) != UCI_OK) {
        goto done;
    }

    if (!ptr.p || uci_save(ctx, ptr.p) != UCI_OK) {
        goto done;
    }

    ret = 0;

done:
    utils_free((void **)&lookup_key);
    uci_free_context(ctx);
    return ret;
}

/**
 * @brief       删除指定 UCI 配置项
 * @param[in]   key UCI 配置路径
 * @return      0：成功 -1：失败
 */
int uci_config_del(const char *key)
{
    struct uci_context *ctx;
    struct uci_ptr ptr;
    char *lookup_key = NULL;
    int ret = -1;

    if (!key || !*key) {
        return -1;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return -1;
    }

    if (uci_config_prepare_ptr(ctx, &ptr, key, NULL, &lookup_key) != 0) {
        goto done;
    }

    if (uci_delete(ctx, &ptr) != UCI_OK) {
        goto done;
    }

    if (!ptr.p || uci_save(ctx, ptr.p) != UCI_OK) {
        goto done;
    }

    ret = 0;

done:
    utils_free((void **)&lookup_key);
    uci_free_context(ctx);
    return ret;
}

/**
 * @brief       提交指定 UCI 配置包的修改
 * @param[in]   package_name UCI 配置包名称
 * @return      0：成功 -1：失败
 */
int uci_config_commit(const char *package_name)
{
    struct uci_context *ctx;
    struct uci_package *pkg = NULL;
    int ret = -1;

    if (!package_name || !*package_name) {
        return -1;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return -1;
    }

    if (uci_load(ctx, package_name, &pkg) != UCI_OK) {
        goto done;
    }

    ret = (uci_commit(ctx, &pkg, false) == UCI_OK) ? 0 : -1;

done:
    if (pkg) {
        uci_unload(ctx, pkg);
    }
    uci_free_context(ctx);
    return ret;
}

/**
 * @brief       执行 UCI 修改操作并立即提交
 * @param[in]   key UCI 配置路径
 * @param[in]   value 可选的配置值，删除时传 NULL
 * @param[in]   action UCI 原子操作函数，如 uci_set/uci_add_list/uci_delete
 * @return      0：成功 -1：失败
 */
static int uci_config_action_commit(const char *key, const char *value,
                                    int (*action)(struct uci_context *, struct uci_ptr *))
{
    struct uci_context *ctx;
    struct uci_ptr ptr;
    char *lookup_key = NULL;
    int ret = -1;

    if (!key || !*key || !action) {
        return -1;
    }

    ctx = uci_alloc_context();
    if (!ctx) {
        return -1;
    }

    if (uci_config_prepare_ptr(ctx, &ptr, key, value, &lookup_key) != 0) {
        goto done;
    }

    if (action(ctx, &ptr) != UCI_OK) {
        goto done;
    }

    ret = uci_config_commit_ptr(ctx, &ptr);

done:
    utils_free((void **)&lookup_key);
    uci_free_context(ctx);
    return ret;
}

/**
 * @brief       设置指定 UCI 配置项并立即提交
 * @param[in]   key UCI 配置路径
 * @param[in]   value 要写入的配置值
 * @return      0：成功 -1：失败
 */
int uci_config_set_commit(const char *key, const char *value)
{
    return uci_config_action_commit(key, value, uci_set);
}

/**
 * @brief       向 UCI 列表类型配置项追加值并立即提交
 * @param[in]   key UCI 配置路径
 * @param[in]   value 要追加的列表项内容
 * @return      0：成功 -1：失败
 */
int uci_config_add_list_commit(const char *key, const char *value)
{
    return uci_config_action_commit(key, value, uci_add_list);
}

/**
 * @brief       删除指定 UCI 配置项并立即提交
 * @param[in]   key UCI 配置路径
 * @return      0：成功 -1：失败
 */
int uci_config_del_commit(const char *key)
{
    return uci_config_action_commit(key, NULL, uci_delete);
}
