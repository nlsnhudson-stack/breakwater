# London road geometry

**Contains OS data © Crown copyright and database right 2026.**

[OS Open Roads](https://www.ordnancesurvey.co.uk/products/os-open-roads), October 2026 edition, provided under the [Open Government Licence v3.0](https://www.nationalarchives.gov.uk/doc/open-government-licence/version/3/). Retain this acknowledgement with the game and its map credits. The extract uses the [Esri UK public service](https://www.arcgis.com/home/item.html?id=6d473f3e67c944c7af309f17fe055874), [Road Link layer](https://services.arcgis.com/qHLhLQrcvEnxjtPr/arcgis/rest/services/OS_OpenRoads/FeatureServer/1).

`london-roads.json` covers motorways and A roads within 25 km of Westminster. The origin is British National Grid E530300 N179650, EPSG 27700. The extract clips links at the circle and records local coordinates to two decimals. Each row in `roads` contains the road number, street name, form of way, primary flag, trunk flag, structure, point array and road class in that order. Blank names and numbers remain empty.

Each point is `[x,z]` in real metres, with `x = easting − 530300` and `z = 179650 − northing`. For a 1 in 10 layout divide both by 10, then offset to the desired Westminster position. Align the map to grid north. Road links are generalised, may collapse a dual carriageway to a single line and carry no elevations. Preserve shared endpoints and check grade separation before joining crossing lines. The circle cuts off some orbital routes, including sections of the M25.
