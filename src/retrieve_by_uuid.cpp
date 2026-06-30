#include "retrieve_by_uuid.hpp"

#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/utils/boost_uuid4.hpp>
#include <userver/server/handlers/exceptions.hpp>

namespace upastebin {

RetrieveHandler::RetrieveHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      pg_(context.FindComponent<userver::components::Postgres>("postgres-db-1")
              .GetCluster()) {}

std::string RetrieveHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
  auto uuid_str = request.GetPathArg("uuid");

  boost::uuids::uuid uuid;
  try {
    uuid = userver::utils::BoostUuidFromString(uuid_str);
  } catch (const std::exception&) {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    return "Invalid UUID format";
  }

  auto result = pg_->Execute(
      userver::storages::postgres::ClusterHostType::kSlave,
      "SELECT text FROM upastebin.texts WHERE uuid = $1::UUID;",
      uuid);

  if (result.Size() == 0) {
    request.GetHttpResponse().SetStatusNotFound();
    return {};
  }

  auto row = result.Front();
  return row["text"].As<std::string>();
}

}  // namespace upastebin
