#include <common.h>
#include <logger.h>
#include <asn1_v2.h>
#include <libft_v2.h>

static t_node_v2 *__asn1_v2_ast_create(const t_node_v2 *node)
{
	if (NULL == node) return (NULL);

	t_asn_v2_node *cst = container_of(node, t_asn_v2_node, base);

	if (cst->kind == ASN_V2_NODE_KIND_NULL) return (__asn1_v2_ast_create(node->next));
	if (cst->token && cst->token->kind == ASN_V2_TOKEN_KIND_SINGLE_CHAR) {
		if (asn1_v2_token_value_eq(*cst->token, ",")) return (__asn1_v2_ast_create(node->next));
		else if (asn1_v2_token_value_eq(*cst->token, "{")) return (__asn1_v2_ast_create(node->next));
		else if (asn1_v2_token_value_eq(*cst->token, "}")) return (__asn1_v2_ast_create(node->next));
	}

	t_asn_v2_node *ast = asn1_v2_node_clone(cst);

	if (NULL != node->nodes) {
		ast->base.nodes = __asn1_v2_ast_create(node->nodes);
	}
	if (NULL != node->next) {
		ast->base.next = __asn1_v2_ast_create(node->next);
	}
	return (&ast->base);
}

int asn1_v2_ast_create(const t_asn_v2_node *cst, t_asn_v2_node **ast)
{
	if (NULL == cst) return (SSL_ERR);
	if (NULL == ast) return (SSL_ERR);

	*ast = NULL;
	t_node_v2 *node = __asn1_v2_ast_create(&cst->base);
	if (NULL != node) {
		*ast = container_of(node, t_asn_v2_node, base);
	}
	return (SSL_OK);
}
