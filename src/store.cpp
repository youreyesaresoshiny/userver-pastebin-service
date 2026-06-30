#include "store.hpp"

#include <userver/components/component_context.hpp>
#include <userver/formats/json/inline.hpp>
#include <userver/http/common_headers.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/utils/boost_uuid4.hpp>
#include <userver/utils/datetime.hpp>

namespace upastebin {

constexpr size_t kMaxPasteSize = 1024 * 1024 * 1024; // 1GB

StoreHandler::StoreHandler(const userver::components::ComponentConfig& config,
                           const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      pg_(context.FindComponent<userver::components::Postgres>("postgres-db-1")
              .GetCluster()) {}

std::string StoreHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
  auto author = request.GetArg("author");
  if (author.empty()) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    return "author parameter is required";
  }

  auto text = request.RequestBody();
  if (text.empty()) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    return "Request body cannot be empty";
  }

  if (text.size() > kMaxPasteSize) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kPayloadTooLarge);
    return "Paste size exceeds maximum limit";
  }

  auto uuid = userver::utils::generators::GenerateBoostUuid();
  auto ip_source = request.GetRemoteAddress().PrimaryAddressString();

  try {
    pg_->Execute(userver::storages::postgres::ClusterHostType::kMaster,
                 "INSERT INTO upastebin.texts (uuid, author, ip_source, text, created_at) VALUES "
                 "($1::UUID, $2, $3, $4, NOW());",
                 uuid, author, ip_source, text);
  } catch (const std::exception& e) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kInternalServerError);
    return std::string("Database error: ") + e.what();
  }

  auto json_response = userver::formats::json::MakeObject("uuid",
                                            userver::utils::ToString(uuid));
  return ToString(json_response);
}

}  // namespace upastebin
